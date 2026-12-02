# CyberShield C Dashboard - Fixed Version

The dashboard is C17. Raylib is used only for window drawing and mouse/keyboard input; the DAA algorithms remain the C implementations under `src/`.

## macOS
Install once: `brew install raylib pkg-config`
Then run: `make gui && ./cybershield_gui`
Or double-click `RUN_GUI_MAC.command`.

## Controls
- Load Sample Logs: 30-record synthetic dataset.
- Load Unsorted Logs: shuffled dataset for sorting demonstration.
- Merge Sort / Quick Sort: sort by event ID.
- Detect Threats: flags IPs with at least 3 FAILED events.
- Algorithm Analysis: displays roles and complexities.
- Search Event ID: click the input box, type/edit the ID, then click Compare Search.
- Event Logs: use mouse wheel to scroll when more than 15 records are loaded.

## Suggested live demo
Load Unsorted Logs -> Merge Sort -> search ID 115 -> Compare Search -> Detect Threats -> Algorithm Analysis.
