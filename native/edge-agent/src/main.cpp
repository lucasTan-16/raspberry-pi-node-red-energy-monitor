#include <arpa/inet.h>
#include <algorithm>
#include <cerrno>
#include <chrono>
#include <cmath>
#include <cctype>
#include <csignal>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fcntl.h>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <netdb.h>
#include <optional>
#include <poll.h>
#include <sstream>
#include <stdexcept>
#include <string>
#include <sys/socket.h>
#include <termios.h>
#include <unistd.h>
#include <vector>

#include <sqlite3.h>

namespace {

volatile std::sig_atomic_t running = 1;

void handle_signal(int) {
    running = 0;
}

struct Options {
    std::string device = "/dev/ttyUSB0";
    int baud = 9600;
    std::string host = "127.0.0.1";
    int port = 1880;
    std::string endpoint = "/energy-monitor/ingest";
    std::string database = "/var/lib/energy-monitor/edge-cache.db";
    std::string source_id = "raspberry-pi-serial";
    std::string api_key;
    int connect_timeout_ms = 3000;
    int simulate_interval_ms = 5000;
    bool simulate = false;
    bool once = false;
};

std::string env_or(const char* name, const std::string& fallback) {
    const char* value = std::getenv(name);
    return value && *value ? value : fallback;
}

int env_int_or(const char* name, int fallback) {
    const std::string value = env_or(name, "");
    if (value.empty()) {
        return fallback;
    }
    try {
        return std::stoi(value);
    } catch (...) {
        throw std::runtime_error(std::string("invalid integer in ") + name + ": " + value);
    }
}

bool env_bool_or(const char* name, bool fallback) {
    std::string value = env_or(name, "");
    if (value.empty()) {
        return fallback;
    }
    for (char& character : value) {
        character = static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
    }
    if (value == "1" || value == "true" || value == "yes" || value == "on") {
        return true;
    }
    if (value == "0" || value == "false" || value == "no" || value == "off") {
        return false;
    }
    throw std::runtime_error(std::string("invalid boolean in ") + name + ": " + value);
}

Options options_from_environment() {
    Options options;
    options.device = env_or("ENERGY_SERIAL_DEVICE", options.device);
    options.baud = env_int_or("ENERGY_SERIAL_BAUD", options.baud);
    options.host = env_or("ENERGY_NODE_RED_HOST", options.host);
    options.port = env_int_or("ENERGY_NODE_RED_PORT", options.port);
    options.endpoint = env_or("ENERGY_NODE_RED_ENDPOINT", options.endpoint);
    options.database = env_or("ENERGY_CACHE_DB", options.database);
    options.source_id = env_or("ENERGY_SOURCE_ID", options.source_id);
    options.api_key = env_or("ENERGY_INGEST_API_KEY", "");
    options.connect_timeout_ms = env_int_or("ENERGY_CONNECT_TIMEOUT_MS", options.connect_timeout_ms);
    options.simulate = env_bool_or("ENERGY_SIMULATE", options.simulate);
    options.simulate_interval_ms = env_int_or("ENERGY_SIMULATE_INTERVAL_MS", options.simulate_interval_ms);
    return options;
}

void print_usage(const char* program) {
    std::cout
        << "Usage: " << program << " [options]\n"
        << "  --device PATH          Serial device (default /dev/ttyUSB0)\n"
        << "  --baud RATE            Serial baud rate (default 9600)\n"
        << "  --host HOST            Node-RED host (default 127.0.0.1)\n"
        << "  --port PORT            Node-RED port (default 1880)\n"
        << "  --endpoint PATH        HTTP ingest path\n"
        << "  --db PATH              SQLite offline queue path\n"
        << "  --source ID            Source identifier stored with samples\n"
        << "  --api-key KEY          X-Energy-Agent-Key header value\n"
        << "  --simulate             Generate samples without serial hardware\n"
        << "  --interval-ms MS       Simulation interval\n"
        << "  --once                 Process one new sample and exit\n"
        << "  --help                  Show this help\n";
}

Options parse_options(int argc, char** argv) {
    Options options = options_from_environment();
    auto value_after = [&](int& index, const std::string& option) -> std::string {
        if (index + 1 >= argc) {
            throw std::runtime_error(option + " requires a value");
        }
        return argv[++index];
    };

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--device") {
            options.device = value_after(i, arg);
        } else if (arg == "--baud") {
            options.baud = std::stoi(value_after(i, arg));
        } else if (arg == "--host") {
            options.host = value_after(i, arg);
        } else if (arg == "--port") {
            options.port = std::stoi(value_after(i, arg));
        } else if (arg == "--endpoint") {
            options.endpoint = value_after(i, arg);
        } else if (arg == "--db") {
            options.database = value_after(i, arg);
        } else if (arg == "--source") {
            options.source_id = value_after(i, arg);
        } else if (arg == "--api-key") {
            options.api_key = value_after(i, arg);
        } else if (arg == "--interval-ms") {
            options.simulate_interval_ms = std::stoi(value_after(i, arg));
        } else if (arg == "--simulate") {
            options.simulate = true;
        } else if (arg == "--once") {
            options.once = true;
        } else if (arg == "--help" || arg == "-h") {
            print_usage(argv[0]);
            std::exit(0);
        } else {
            throw std::runtime_error("unknown option: " + arg);
        }
    }

    if (options.port < 1 || options.port > 65535) {
        throw std::runtime_error("port must be between 1 and 65535");
    }
    if (options.simulate_interval_ms < 100) {
        throw std::runtime_error("simulation interval must be at least 100 ms");
    }
    if (options.endpoint.empty() || options.endpoint.front() != '/') {
        throw std::runtime_error("endpoint must start with '/'");
    }
    return options;
}

std::string iso8601_utc_now() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t time = std::chrono::system_clock::to_time_t(now);
    std::tm utc{};
    gmtime_r(&time, &utc);
    std::ostringstream output;
    output << std::put_time(&utc, "%Y-%m-%dT%H:%M:%SZ");
    return output.str();
}

std::string json_escape(const std::string& input) {
    std::ostringstream output;
    for (const unsigned char character : input) {
        switch (character) {
            case '\"': output << "\\\""; break;
            case '\\': output << "\\\\"; break;
            case '\b': output << "\\b"; break;
            case '\f': output << "\\f"; break;
            case '\n': output << "\\n"; break;
            case '\r': output << "\\r"; break;
            case '\t': output << "\\t"; break;
            default:
                if (character < 0x20) {
                    output << "\\u" << std::hex << std::setw(4) << std::setfill('0')
                           << static_cast<int>(character) << std::dec;
                } else {
                    output << character;
                }
        }
    }
    return output.str();
}

std::optional<std::vector<double>> parse_csv_measurements(const std::string& input) {
    std::stringstream stream(input);
    std::string token;
    std::vector<double> values;
    while (std::getline(stream, token, ',')) {
        try {
            std::size_t consumed = 0;
            const double value = std::stod(token, &consumed);
            if (consumed != token.size() || !std::isfinite(value)) {
                return std::nullopt;
            }
            values.push_back(value);
        } catch (...) {
            return std::nullopt;
        }
    }
    if (values.size() != 3) {
        return std::nullopt;
    }
    return values;
}

std::string make_payload(const Options& options,
                         const std::string& raw,
                         std::uint64_t sequence,
                         bool simulated) {
    std::ostringstream output;
    output << std::fixed << std::setprecision(3)
           << "{\"schemaVersion\":1"
           << ",\"source\":\"" << json_escape(options.source_id) << "\""
           << ",\"capturedAt\":\"" << iso8601_utc_now() << "\""
           << ",\"sequence\":" << sequence
           << ",\"transport\":\"" << (simulated ? "simulated" : "serial") << "\""
           << ",\"raw\":\"" << json_escape(raw) << "\"";

    const auto measurements = parse_csv_measurements(raw);
    if (measurements) {
        output << ",\"measurements\":{"
               << "\"watts\":" << (*measurements)[0]
               << ",\"voltage\":" << (*measurements)[1]
               << ",\"current\":" << (*measurements)[2]
               << "}";
    }
    output << "}";
    return output.str();
}

speed_t serial_speed(int baud) {
    switch (baud) {
        case 1200: return B1200;
        case 2400: return B2400;
        case 4800: return B4800;
        case 9600: return B9600;
        case 19200: return B19200;
        case 38400: return B38400;
        case 57600: return B57600;
        case 115200: return B115200;
        default: throw std::runtime_error("unsupported baud rate: " + std::to_string(baud));
    }
}

class SerialReader {
public:
    SerialReader(const std::string& device, int baud) {
        descriptor_ = ::open(device.c_str(), O_RDONLY | O_NOCTTY | O_NONBLOCK);
        if (descriptor_ < 0) {
            throw std::runtime_error("cannot open serial device " + device + ": " + std::strerror(errno));
        }

        termios settings{};
        if (tcgetattr(descriptor_, &settings) != 0) {
            const std::string error = std::strerror(errno);
            ::close(descriptor_);
            descriptor_ = -1;
            throw std::runtime_error("tcgetattr failed: " + error);
        }
        cfmakeraw(&settings);
        const speed_t speed = serial_speed(baud);
        cfsetispeed(&settings, speed);
        cfsetospeed(&settings, speed);
        settings.c_cflag |= CLOCAL | CREAD;
        settings.c_cflag &= ~CSTOPB;
        settings.c_cflag &= ~CRTSCTS;
        settings.c_cflag &= ~PARENB;
        settings.c_cflag = (settings.c_cflag & ~CSIZE) | CS8;
        settings.c_cc[VMIN] = 0;
        settings.c_cc[VTIME] = 0;
        if (tcsetattr(descriptor_, TCSANOW, &settings) != 0) {
            const std::string error = std::strerror(errno);
            ::close(descriptor_);
            descriptor_ = -1;
            throw std::runtime_error("tcsetattr failed: " + error);
        }
        tcflush(descriptor_, TCIFLUSH);
    }

    ~SerialReader() {
        if (descriptor_ >= 0) {
            ::close(descriptor_);
        }
    }

    bool read_line(std::string& line, int timeout_ms) {
        if (extract_line(line)) {
            return true;
        }

        pollfd descriptor{descriptor_, POLLIN, 0};
        const int ready = ::poll(&descriptor, 1, timeout_ms);
        if (ready < 0) {
            if (errno == EINTR) {
                return false;
            }
            throw std::runtime_error(std::string("serial poll failed: ") + std::strerror(errno));
        }
        if (ready == 0) {
            return false;
        }
        if (descriptor.revents & (POLLERR | POLLHUP | POLLNVAL)) {
            throw std::runtime_error("serial device disconnected");
        }

        char chunk[512];
        const ssize_t bytes = ::read(descriptor_, chunk, sizeof(chunk));
        if (bytes < 0 && errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR) {
            throw std::runtime_error(std::string("serial read failed: ") + std::strerror(errno));
        }
        if (bytes > 0) {
            buffer_.append(chunk, static_cast<std::size_t>(bytes));
            if (buffer_.size() > 8192) {
                buffer_.erase(0, buffer_.size() - 4096);
            }
        }
        return extract_line(line);
    }

private:
    bool extract_line(std::string& line) {
        const auto newline = buffer_.find('\n');
        if (newline == std::string::npos) {
            return false;
        }
        line = buffer_.substr(0, newline);
        buffer_.erase(0, newline + 1);
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        return true;
    }

    int descriptor_ = -1;
    std::string buffer_;
};

struct PendingSample {
    sqlite3_int64 id;
    std::string payload;
};

class SqliteQueue {
public:
    explicit SqliteQueue(const std::string& path) {
        const std::filesystem::path database_path(path);
        if (database_path.has_parent_path()) {
            std::filesystem::create_directories(database_path.parent_path());
        }
        if (sqlite3_open_v2(path.c_str(), &database_, SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE,
                            nullptr) != SQLITE_OK) {
            const std::string error = database_ ? sqlite3_errmsg(database_) : "unknown SQLite error";
            if (database_) {
                sqlite3_close(database_);
                database_ = nullptr;
            }
            throw std::runtime_error("cannot open SQLite queue: " + error);
        }
        sqlite3_busy_timeout(database_, 5000);
        execute("PRAGMA journal_mode=WAL;");
        execute("PRAGMA synchronous=FULL;");
        execute(
            "CREATE TABLE IF NOT EXISTS outbound_samples ("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP,"
            "payload TEXT NOT NULL,"
            "attempts INTEGER NOT NULL DEFAULT 0,"
            "last_error TEXT"
            ");");
        execute("CREATE INDEX IF NOT EXISTS idx_outbound_samples_id ON outbound_samples(id);");
    }

    ~SqliteQueue() {
        if (database_) {
            sqlite3_close(database_);
        }
    }

    sqlite3_int64 enqueue(const std::string& payload) {
        sqlite3_stmt* statement = nullptr;
        prepare("INSERT INTO outbound_samples(payload) VALUES(?1);", &statement);
        sqlite3_bind_text(statement, 1, payload.c_str(), -1, SQLITE_TRANSIENT);
        step_done(statement, "enqueue sample");
        sqlite3_finalize(statement);
        return sqlite3_last_insert_rowid(database_);
    }

    std::vector<PendingSample> pending(int limit) {
        sqlite3_stmt* statement = nullptr;
        prepare("SELECT id, payload FROM outbound_samples ORDER BY id LIMIT ?1;", &statement);
        sqlite3_bind_int(statement, 1, limit);
        std::vector<PendingSample> samples;
        int result = SQLITE_ROW;
        while ((result = sqlite3_step(statement)) == SQLITE_ROW) {
            const auto* text = reinterpret_cast<const char*>(sqlite3_column_text(statement, 1));
            samples.push_back({sqlite3_column_int64(statement, 0), text ? text : ""});
        }
        if (result != SQLITE_DONE) {
            const std::string error = sqlite3_errmsg(database_);
            sqlite3_finalize(statement);
            throw std::runtime_error("read pending samples failed: " + error);
        }
        sqlite3_finalize(statement);
        return samples;
    }

    void acknowledge(sqlite3_int64 id) {
        sqlite3_stmt* statement = nullptr;
        prepare("DELETE FROM outbound_samples WHERE id=?1;", &statement);
        sqlite3_bind_int64(statement, 1, id);
        step_done(statement, "acknowledge sample");
        sqlite3_finalize(statement);
    }

    void mark_failure(sqlite3_int64 id, const std::string& error) {
        sqlite3_stmt* statement = nullptr;
        prepare(
            "UPDATE outbound_samples SET attempts=attempts+1, last_error=?2 WHERE id=?1;",
            &statement);
        sqlite3_bind_int64(statement, 1, id);
        sqlite3_bind_text(statement, 2, error.c_str(), -1, SQLITE_TRANSIENT);
        step_done(statement, "record delivery failure");
        sqlite3_finalize(statement);
    }

    sqlite3_int64 size() const {
        sqlite3_stmt* statement = nullptr;
        prepare("SELECT COUNT(*) FROM outbound_samples;", &statement);
        const int result = sqlite3_step(statement);
        if (result != SQLITE_ROW) {
            const std::string error = sqlite3_errmsg(database_);
            sqlite3_finalize(statement);
            throw std::runtime_error("count pending samples failed: " + error);
        }
        const sqlite3_int64 count = sqlite3_column_int64(statement, 0);
        sqlite3_finalize(statement);
        return count;
    }

private:
    void execute(const char* sql) {
        char* error = nullptr;
        if (sqlite3_exec(database_, sql, nullptr, nullptr, &error) != SQLITE_OK) {
            const std::string message = error ? error : "unknown SQLite error";
            sqlite3_free(error);
            throw std::runtime_error(message);
        }
    }

    void prepare(const char* sql, sqlite3_stmt** statement) const {
        if (sqlite3_prepare_v2(database_, sql, -1, statement, nullptr) != SQLITE_OK) {
            throw std::runtime_error(sqlite3_errmsg(database_));
        }
    }

    void step_done(sqlite3_stmt* statement, const char* operation) {
        if (sqlite3_step(statement) != SQLITE_DONE) {
            const std::string error = sqlite3_errmsg(database_);
            throw std::runtime_error(std::string(operation) + " failed: " + error);
        }
    }

    sqlite3* database_ = nullptr;
};

int connect_with_timeout(const std::string& host, int port, int timeout_ms, std::string& error) {
    addrinfo hints{};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    addrinfo* addresses = nullptr;
    const std::string port_text = std::to_string(port);
    const int lookup = getaddrinfo(host.c_str(), port_text.c_str(), &hints, &addresses);
    if (lookup != 0) {
        error = gai_strerror(lookup);
        return -1;
    }

    int connected_socket = -1;
    for (addrinfo* address = addresses; address; address = address->ai_next) {
        const int socket_descriptor = ::socket(address->ai_family, address->ai_socktype, address->ai_protocol);
        if (socket_descriptor < 0) {
            continue;
        }
        const int original_flags = fcntl(socket_descriptor, F_GETFL, 0);
        fcntl(socket_descriptor, F_SETFL, original_flags | O_NONBLOCK);
        int result = ::connect(socket_descriptor, address->ai_addr, address->ai_addrlen);
        if (result < 0 && errno == EINPROGRESS) {
            pollfd descriptor{socket_descriptor, POLLOUT, 0};
            result = ::poll(&descriptor, 1, timeout_ms);
            if (result > 0) {
                int socket_error = 0;
                socklen_t length = sizeof(socket_error);
                if (getsockopt(socket_descriptor, SOL_SOCKET, SO_ERROR, &socket_error, &length) != 0 ||
                    socket_error != 0) {
                    errno = socket_error ? socket_error : errno;
                    result = -1;
                } else {
                    result = 0;
                }
            } else {
                errno = result == 0 ? ETIMEDOUT : errno;
                result = -1;
            }
        }
        if (result == 0) {
            fcntl(socket_descriptor, F_SETFL, original_flags);
            connected_socket = socket_descriptor;
            break;
        }
        error = std::strerror(errno);
        ::close(socket_descriptor);
    }
    freeaddrinfo(addresses);
    if (connected_socket < 0 && error.empty()) {
        error = "no address could be reached";
    }
    return connected_socket;
}

bool send_all(int descriptor, const std::string& data, std::string& error) {
    std::size_t sent = 0;
    while (sent < data.size()) {
        const ssize_t bytes = ::send(descriptor, data.data() + sent, data.size() - sent, MSG_NOSIGNAL);
        if (bytes < 0) {
            if (errno == EINTR) {
                continue;
            }
            error = std::strerror(errno);
            return false;
        }
        sent += static_cast<std::size_t>(bytes);
    }
    return true;
}

bool post_sample(const Options& options, const std::string& payload, std::string& error) {
    const int descriptor = connect_with_timeout(options.host, options.port,
                                                options.connect_timeout_ms, error);
    if (descriptor < 0) {
        return false;
    }

    timeval timeout{};
    timeout.tv_sec = options.connect_timeout_ms / 1000;
    timeout.tv_usec = (options.connect_timeout_ms % 1000) * 1000;
    setsockopt(descriptor, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    setsockopt(descriptor, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));

    std::ostringstream request;
    request << "POST " << options.endpoint << " HTTP/1.1\r\n"
            << "Host: " << options.host << ':' << options.port << "\r\n"
            << "Content-Type: application/json\r\n"
            << "Content-Length: " << payload.size() << "\r\n"
            << "Connection: close\r\n";
    if (!options.api_key.empty()) {
        request << "X-Energy-Agent-Key: " << options.api_key << "\r\n";
    }
    request << "\r\n" << payload;

    if (!send_all(descriptor, request.str(), error)) {
        ::close(descriptor);
        return false;
    }

    std::string response;
    char buffer[1024];
    while (response.find("\r\n") == std::string::npos && response.size() < 4096) {
        const ssize_t bytes = ::recv(descriptor, buffer, sizeof(buffer), 0);
        if (bytes == 0) {
            break;
        }
        if (bytes < 0) {
            if (errno == EINTR) {
                continue;
            }
            error = std::strerror(errno);
            ::close(descriptor);
            return false;
        }
        response.append(buffer, static_cast<std::size_t>(bytes));
    }
    ::close(descriptor);

    const auto line_end = response.find("\r\n");
    const std::string status_line = response.substr(0, line_end);
    std::istringstream status(status_line);
    std::string version;
    int code = 0;
    status >> version >> code;
    if (version.rfind("HTTP/", 0) != 0 || code < 200 || code >= 300) {
        error = status_line.empty() ? "empty HTTP response" : status_line;
        return false;
    }
    return true;
}

void flush_queue(SqliteQueue& queue, const Options& options) {
    int delivered = 0;
    while (running && delivered < 256) {
        const auto samples = queue.pending(32);
        if (samples.empty()) {
            break;
        }
        for (const auto& sample : samples) {
            std::string error;
            if (!post_sample(options, sample.payload, error)) {
                queue.mark_failure(sample.id, error);
                std::cerr << "delivery deferred for sample " << sample.id << ": " << error
                          << " (queued=" << queue.size() << ")\n";
                return;
            }
            queue.acknowledge(sample.id);
            ++delivered;
        }
    }
    if (delivered > 0) {
        std::cout << "delivered " << delivered << " queued sample(s); remaining="
                  << queue.size() << '\n';
    }
}

std::string simulated_sample(std::uint64_t sequence) {
    const double phase = static_cast<double>(sequence % 60) / 60.0 * 6.283185307179586;
    const double watts = 750.0 + 130.0 * std::sin(phase);
    const double voltage = 230.0 + 2.5 * std::cos(phase * 0.7);
    const double current = watts / voltage;
    std::ostringstream value;
    value << std::fixed << std::setprecision(3) << watts << ',' << voltage << ',' << current;
    return value.str();
}

}  // namespace

int main(int argc, char** argv) {
    try {
        const Options options = parse_options(argc, argv);
        std::signal(SIGINT, handle_signal);
        std::signal(SIGTERM, handle_signal);

        SqliteQueue queue(options.database);
        std::optional<SerialReader> serial;
        if (!options.simulate) {
            serial.emplace(options.device, options.baud);
            std::cout << "reading serial data from " << options.device << " at " << options.baud
                      << " baud\n";
        } else {
            std::cout << "simulation mode enabled; interval=" << options.simulate_interval_ms << " ms\n";
        }
        std::cout << "SQLite queue: " << options.database << "; pending=" << queue.size() << '\n';
        std::cout << "Node-RED endpoint: http://" << options.host << ':' << options.port
                  << options.endpoint << '\n';

        flush_queue(queue, options);
        std::uint64_t sequence = static_cast<std::uint64_t>(
            std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::system_clock::now().time_since_epoch()).count());
        auto next_simulation = std::chrono::steady_clock::now();
        auto next_flush = std::chrono::steady_clock::now() + std::chrono::seconds(5);

        while (running) {
            std::string raw;
            bool received = false;
            if (options.simulate) {
                const auto now = std::chrono::steady_clock::now();
                if (now >= next_simulation) {
                    raw = simulated_sample(sequence);
                    received = true;
                    next_simulation = now + std::chrono::milliseconds(options.simulate_interval_ms);
                } else {
                    const auto wait = std::min(
                        std::chrono::duration_cast<std::chrono::milliseconds>(next_simulation - now),
                        std::chrono::milliseconds(250));
                    ::poll(nullptr, 0, static_cast<int>(wait.count()));
                }
            } else {
                received = serial->read_line(raw, 1000);
            }

            if (received && !raw.empty()) {
                const std::string payload = make_payload(options, raw, sequence++, options.simulate);
                const sqlite3_int64 id = queue.enqueue(payload);
                std::cout << "queued sample " << id << ": " << raw << '\n';
                flush_queue(queue, options);
                next_flush = std::chrono::steady_clock::now() + std::chrono::seconds(5);
                if (options.once) {
                    break;
                }
            }

            if (std::chrono::steady_clock::now() >= next_flush) {
                flush_queue(queue, options);
                next_flush = std::chrono::steady_clock::now() + std::chrono::seconds(5);
            }
        }
        std::cout << "edge agent stopped; pending samples=" << queue.size() << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "energy-edge-agent: " << error.what() << '\n';
        return 1;
    }
}
