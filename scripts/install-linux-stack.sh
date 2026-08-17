#!/bin/sh
set -eu

INSTALL_ROOT=/opt/energy-monitor
CONFIG_ROOT=/etc/energy-monitor
STATE_ROOT=/var/lib/energy-monitor
SERVICE_USER=energy-monitor
SIMULATE=0
START_SERVICES=1

usage() {
    echo "Usage: sudo $0 [--simulate] [--no-start]"
    echo "  --simulate  Run the C++ edge agent without serial hardware"
    echo "  --no-start  Install and enable units without starting them"
}

while [ "$#" -gt 0 ]; do
    case "$1" in
        --simulate) SIMULATE=1 ;;
        --no-start) START_SERVICES=0 ;;
        --help|-h) usage; exit 0 ;;
        *) echo "Unknown option: $1" >&2; usage >&2; exit 2 ;;
    esac
    shift
done

if [ "$(id -u)" -ne 0 ]; then
    echo "Run this installer as root." >&2
    exit 1
fi

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
SOURCE_ROOT=$(CDPATH= cd -- "$SCRIPT_DIR/.." && pwd)

for command in node npm make gcc install systemctl openssl sed useradd usermod getent; do
    if ! command -v "$command" >/dev/null 2>&1; then
        echo "Required command not found: $command" >&2
        exit 1
    fi
done

if ! id "$SERVICE_USER" >/dev/null 2>&1; then
    useradd --system --home-dir "$STATE_ROOT" --create-home \
        --shell /usr/sbin/nologin "$SERVICE_USER"
fi
if getent group dialout >/dev/null 2>&1; then
    usermod -a -G dialout "$SERVICE_USER"
fi

install -d -m 0755 "$INSTALL_ROOT" "$INSTALL_ROOT/scripts"
install -d -m 0755 "$INSTALL_ROOT/native/edge-agent/bin"
install -d -m 0750 -o "$SERVICE_USER" -g "$SERVICE_USER" \
    "$STATE_ROOT" "$STATE_ROOT/node-red"
install -d -m 0750 -o root -g "$SERVICE_USER" "$CONFIG_ROOT"

install -m 0644 "$SOURCE_ROOT/package.json" "$INSTALL_ROOT/package.json"
if [ -f "$SOURCE_ROOT/package-lock.json" ]; then
    install -m 0644 "$SOURCE_ROOT/package-lock.json" "$INSTALL_ROOT/package-lock.json"
fi
install -m 0644 "$SOURCE_ROOT/flows.json" "$INSTALL_ROOT/flows.json"
install -m 0644 "$SOURCE_ROOT/settings.js" "$INSTALL_ROOT/settings.js"
install -m 0755 "$SOURCE_ROOT/scripts/node-red-guardian.js" \
    "$INSTALL_ROOT/scripts/node-red-guardian.js"

echo "Installing production Node-RED dependencies..."
(cd "$INSTALL_ROOT" && npm ci --omit=dev)

echo "Building the native C++ edge agent..."
make -C "$SOURCE_ROOT/native/edge-agent" clean
make -C "$SOURCE_ROOT/native/edge-agent" native
install -m 0755 "$SOURCE_ROOT/native/edge-agent/bin/energy-edge-agent" \
    "$INSTALL_ROOT/native/edge-agent/bin/energy-edge-agent"

install -m 0644 "$SOURCE_ROOT/deploy/systemd/energy-monitor.service" \
    /etc/systemd/system/energy-monitor.service
install -m 0644 "$SOURCE_ROOT/deploy/systemd/energy-edge-agent.service" \
    /etc/systemd/system/energy-edge-agent.service

if [ -f "$CONFIG_ROOT/node-red.env" ] && [ -f "$CONFIG_ROOT/edge-agent.env" ]; then
    echo "Keeping existing configuration in $CONFIG_ROOT"
elif [ -e "$CONFIG_ROOT/node-red.env" ] || [ -e "$CONFIG_ROOT/edge-agent.env" ]; then
    echo "Configuration is incomplete: keep both env files or remove both before reinstalling." >&2
    exit 1
else
    AGENT_KEY=$(openssl rand -hex 32)
    sed "s/replace-with-a-long-random-value/$AGENT_KEY/" \
        "$SOURCE_ROOT/deploy/systemd/node-red.env.example" > "$CONFIG_ROOT/node-red.env"
    sed -e "s/replace-with-a-long-random-value/$AGENT_KEY/" \
        -e "s/^ENERGY_SIMULATE=.*/ENERGY_SIMULATE=$SIMULATE/" \
        "$SOURCE_ROOT/native/edge-agent/config/edge-agent.env.example" > "$CONFIG_ROOT/edge-agent.env"
    chmod 0640 "$CONFIG_ROOT/node-red.env" "$CONFIG_ROOT/edge-agent.env"
    chown root:"$SERVICE_USER" "$CONFIG_ROOT/node-red.env" "$CONFIG_ROOT/edge-agent.env"
fi

systemctl daemon-reload
systemctl enable energy-monitor.service energy-edge-agent.service
if [ "$START_SERVICES" -eq 1 ]; then
    systemctl restart energy-monitor.service
    systemctl restart energy-edge-agent.service
fi

echo "Installed Linux runtime stack."
echo "Health: curl http://127.0.0.1:1880/energy-monitor/healthz"
echo "Logs:   journalctl -u energy-monitor -u energy-edge-agent -f"
