# Roadmap

Stage 1 — base (done)
  launcher with key check, kernel module read/write, D3D11 surface,
  markers, assist, angle writer, settings persistence.

Stage 2 — layout pipeline (next, blocks the rest)
  - tooling/parse_dump.py: reads the dump, emits layout.ini
  - resolve types by field shape, not name (names are regenerated each build)
  - node list: top, neck, chest, pelvis, hands, feet
  - done when markers appear on a fresh build without touching C++

Stage 3 — marker parity
  node skeleton, weapon, armour, stance, local vital, group colours,
  view lines, off-screen arrows, label truncation, per-type max range
  done when it matches a commercial build side by side

Stage 4 — world markers
  loose items, containers, doors, dropped items, vehicle markers
  rarity filter, value labels, per-category distance filter
  done when dropped items appear within 1s

Stage 5 — radar
  auto zoom, rotate with view, per-category dots, off-screen clamp
  done when capture software records the surface invisible

Stage 6 — assist parity
  node selection, line-of-sight test, velocity prediction, smoothing curve,
  jitter, key picker, angle writer for quaternion storage
  done at 20/20 hits at 150m

Stage 7 — identifier changer
  disk serial, volume GUID, board UUID, MAC, MachineGuid, monitor and GPU
  serial. Kernel level, restored on reboot.
  done when a fresh account works on a flagged machine

Stage 8 — hardening
  module: randomised device name, clear the loaded-module tables, unlink
  client: renamed binary, stripped imports, delay-load
  layout: fetch on launch, bundled fallback