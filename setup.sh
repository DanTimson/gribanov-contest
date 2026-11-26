#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
if [[ $# -gt 1 || ( $# -eq 1 && $1 != --install ) ]]; then
    echo 'Usage: bash setup.sh [--install]' >&2
    exit 2
fi
source /etc/os-release
printf 'Distribution: %s (%s)\nKernel: %s\nProject: %s\n' "$PRETTY_NAME" "${WSL_DISTRO_NAME:-native Linux}" "$(uname -r)" "$PWD"
df -h .
if [[ ${1:-} == --install ]]; then
    if [[ $ID != ubuntu && $ID != debian ]]; then
        echo 'Automatic installation supports Ubuntu and Debian.' >&2
        exit 1
    fi
    sudo apt-get update
    sudo apt-get install --no-install-recommends build-essential python3
fi
missing=0
for program in g++ make python3; do
    if command -v "$program" >/dev/null; then
        "$program" --version | head -n 1
    else
        echo "Missing: $program"
        missing=1
    fi
done
if (( missing )); then
    echo 'On Ubuntu, run bash setup.sh --install and repeat the check.' >&2
    exit 1
fi
probe=$(mktemp -d)
trap 'rm -rf -- "$probe"' EXIT
cat > "$probe/check.cpp" <<'CPP'
#include <optional>
int main() {
    const std::optional<int> result = 0;
    return result.value();
}
CPP
standard=${STD:-c++20}
g++ "-std=$standard" -O2 -Wall -Werror -Wsign-compare -fsanitize=address,undefined \
    -fno-sanitize-recover=all "$probe/check.cpp" -o "$probe/check"
"$probe/check"
echo "$standard and ASan/UBSan compile-and-run probe passed."
