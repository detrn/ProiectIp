#!/bin/sh
set -eu
cd "$(dirname "$0")/.."

work_dir=$(mktemp -d)
server_pid=
cleanup() {
    if [ -n "$server_pid" ]; then
        kill "$server_pid" 2>/dev/null || true
        wait "$server_pid" 2>/dev/null || true
    fi
    rm -rf "$work_dir"
}
trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM

cat > "$work_dir/xorg.conf" <<'CONFIG'
Section "Device"
    Identifier "Dummy"
    Driver "dummy"
    VideoRam 256000
EndSection
Section "Monitor"
    Identifier "Monitor"
    HorizSync 28-80
    VertRefresh 48-75
EndSection
Section "Screen"
    Identifier "Screen"
    Device "Dummy"
    Monitor "Monitor"
    DefaultDepth 24
    SubSection "Display"
        Depth 24
        Modes "1024x768"
    EndSubSection
EndSection
CONFIG

Xorg -displayfd 3 -noreset -nolisten tcp -logfile "$work_dir/Xorg.log" \
    -config "$work_dir/xorg.conf" 3>"$work_dir/display" >"$work_dir/server.log" 2>&1 &
server_pid=$!
attempt=0
while [ ! -s "$work_dir/display" ]; do
    if [ "$attempt" -ge 50 ] || ! kill -0 "$server_pid" 2>/dev/null; then
        cat "$work_dir/server.log" >&2
        exit 1
    fi
    attempt=$((attempt + 1))
    sleep 0.1
done

export DISPLAY=":$(cat "$work_dir/display")"
export MESA_SHADER_CACHE_DISABLE=true
make all test-graphics
./build/roboban --smoke
