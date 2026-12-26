#!/bin/sh
# Build the two streaming kernels. Link the archive with both C model objects.
set -eu
out=${1:?usage: build.sh OUTPUT.a}
case "$out" in
    /*) ;;
    *) out="$PWD/$out" ;;
esac
cd "$(dirname "$0")"
blood check
blood lint
blood build nam --emit staticlib --release --opt 3 -o "$out"
