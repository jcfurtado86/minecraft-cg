#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
bash OBTER_MINIAUDIO.sh
make run
