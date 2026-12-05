#!/usr/bin/env bash
# Versão single-header oficial, compatível com MINIAUDIO_IMPLEMENTATION.
set -euo pipefail
cd "$(dirname "$0")"
versao=0.11.21
url="https://raw.githubusercontent.com/mackron/miniaudio/${versao}/miniaudio.h"
valido() { [[ -s "$1" ]] && [[ $(wc -c < "$1") -gt 1000000 ]] && grep -q 'miniaudio - v0.11.21' "$1" && grep -q 'MINIAUDIO_IMPLEMENTATION' "$1"; }
if valido miniaudio.h; then exit 0; fi
tmp=$(mktemp ./miniaudio.h.XXXXXX)
trap 'rm -f "$tmp"' EXIT
if command -v curl >/dev/null; then
  curl --fail --location --retry 2 --connect-timeout 15 "$url" -o "$tmp"
elif command -v wget >/dev/null; then
  wget -O "$tmp" "$url"
else
  echo 'É necessário curl ou wget. Também é possível baixar miniaudio.h v0.11.21 pelo endereço:' >&2
  echo "$url" >&2; exit 1
fi
if ! valido "$tmp"; then echo 'Cabeçalho incorreto ou incompleto.' >&2; exit 1; fi
mv "$tmp" miniaudio.h
