#!/usr/bin/env bash
set -euo pipefail
find lib bin -type f \( -name '*.cc' -o -name '*.h' \) -print0 | xargs -0 clang-format -i
