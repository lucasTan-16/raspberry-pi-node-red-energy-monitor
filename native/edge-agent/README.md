# Energy edge agent (C++17)

This Linux application reads newline-delimited measurements from a serial port,
stores every sample in SQLite, and sends the queued JSON payloads to Node-RED with
a raw POSIX TCP socket and HTTP/1.1. A row is deleted only after a 2xx response,
which makes the SQLite table a durable offline store-and-forward queue.

Serial input format:

```text
watts,voltage,current\n
812.4,229.8,3.535\n
```

## Native Raspberry Pi build

```sh
sudo apt install build-essential libsqlite3-dev
make native
./bin/energy-edge-agent --simulate --once --db /tmp/edge-cache.db
```

## ARM64 cross compilation

Install an AArch64 toolchain and provide a Raspberry Pi sysroot containing the
SQLite headers and library:

```sh
make cross \
  CROSS_COMPILE=aarch64-linux-gnu- \
  SYSROOT=/opt/rpi-sysroot
file bin/energy-edge-agent
```

Run `make clean` before switching between native and cross builds. The executable
accepts command-line options shown by `--help`; the same settings can be supplied
with the variables in `config/edge-agent.env.example`.
