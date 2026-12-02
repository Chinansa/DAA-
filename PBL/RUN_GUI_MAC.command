#!/bin/bash
cd "$(dirname "$0")"
if ! command -v brew >/dev/null 2>&1; then
  echo "Homebrew is required to install raylib. Install Homebrew first, then rerun."
  read -n 1 -s -r -p "Press any key to close..."
  exit 1
fi
if ! pkg-config --exists raylib 2>/dev/null; then
  echo "Installing raylib..."
  brew install raylib pkg-config
fi
make gui && ./cybershield_gui
