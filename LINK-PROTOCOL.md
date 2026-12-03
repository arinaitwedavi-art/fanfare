# Surface ↔ MIDI Surface link protocol (v1)

Desktop app: **Surface** (`surface-next`), Windows.
Phone app: **MIDI Surface** (`midi-surface`), Android.
This document is the contract for both sessions. Do not change it in one app without changing the other.

## 1. What travels where

| Channel | Carries | Why |
|---|---|---|
| **USB MIDI** (existing) | Control values: CC in both directions, notes, clock, panic | Low latency, already works, no network needed |
| **Wi-Fi TCP** (new) | Layout, widget names, types, CC assignments, initial values, pairing, status | Large/structured data that MIDI cannot carry well |

Wi-Fi is **not** in the audio path. Performance values stay on USB MIDI. TCP only carries the widget list and metadata, plus an optional value sync for widgets that have no CC.

## 2. Transport

- TCP, IPv4, LAN only.
- Default port **47832** (configurable on the desktop).
- UTF-8, **one JSON object per line**, terminated by `\n`.
- Max line length 64 KB. Larger lines are rejected.
- The desktop is the server. The phone is the client.
- Optional UDP discovery on **47833** (later; v1 uses a typed IP + port).

## 3. Pairing

1. Desktop Settings → **Android link** shows: enabled, IP, port, a 6-digit **pairing code**, connected clients.
2. Phone Settings → **Desktop link**: IP, port, pairing code, Connect.
3. Phone connects and sends:

```json
{"type":"hello","protocol":1,"client":"midi-surface","code":"482913"}
```

4. Desktop verifies the code (5 attempts per minute, then refuse for 60 s). On success:

```json
{"type":"welcome","protocol":1,"server":"Surface","rig":"Sunday set","token":"<opaque>","revision":12}
```

5. Phone stores `token` and uses it on every reconnect:

```json
{"type":"hello","protocol":1,"client":"midi-surface","token":"<opaque>"}
```

6. A new code is generated each desktop session; tokens remain valid until the desktop clears them in Settings.

## 4. Connection lifecycle

- After `welcome`, the desktop sends the full **layout** (section 6).
- Phone replies `layoutAck` with the revision.
- Desktop sends `value` only for widgets whose value cannot be trusted from CC feedback (initial state / no CC).
- Heartbeat every 5 s: phone sends `ping`, desktop replies `pong`. No traffic for 15 s → phone reconnects; desktop drops the client.
- Reconnect: exponential backoff 1, 2, 4, 8, 15 s (cap).
- On desktop layout change: increment `revision`, send a new `layout`. Phone replaces its synced page.
- On desktop close: send `bye`, close the socket. Phone keeps the last layout and marks it stale.

## 5. Message envelope

Every message is a JSON object with `type`. Unknown fields are ignored. Unknown `type` is ignored.

### Phone → desktop

```json
{"type":"hello","protocol":1,"client":"midi-surface","code":"482913"}
{"type":"hello","protocol":1,"client":"midi-surface","token":"<opaque>"}
{"type":"layoutAck","revision":12}
{"type":"ping","t":123456}
{"type":"set","id":"part1.fader","v":0.62}      // optional, only for no-CC widgets
{"type":"bye"}
```

### Desktop → phone

```json
{"type":"welcome","protocol":1,"server":"Surface","rig":"Sunday set","token":"<opaque>","revision":12}
{"type":"layout","revision":12,"rig":"Sunday set","widgets":[ ... ]}
{"type":"value","id":"part1.fader","v":0.62}
{"type":"pong","t":123456}
{"type":"error","code":"bad_code","message":"Wrong pairing code"}
{"type":"bye"}
```

`v` is always **normalised 0.0 – 1.0**, regardless of the widget's display format.

## 6. Layout

```json
{
  "type":"layout",
  "protocol":1,
  "revision":12,
  "rig":"Sunday set",
  "pageName":"Live",
  "widgets":[
    {
      "id":"part1.fader",
      "kind":"fader",
      "label":"Part 1",
      "ch":1,
      "cc":20,
      "min":0,
      "max":127,
      "invert":false,
      "v":0.72,
      "color":"#2f8fa3",
      "order":0,
      "format":"db",
      "showOnPhone":true
    },
    {
      "id":"part1.knob",
      "kind":"knob",
      "label":"Cutoff",
      "ch":1,
      "cc":21,
      "min":0,
      "max":127,
      "invert":false,
      "v":0.34,
      "color":"#c98a4a",
      "order":1,
      "format":"percent",
      "showOnPhone":true
    },
    {
      "id":"part1.mute",
      "kind":"button",
      "buttonMode":"toggle",
      "label":"M",
      "ch":1,
      "cc":22,
      "onValue":127,
      "offValue":0,
      "v":0,
      "color":"#e06a63",
      "order":2,
      "showOnPhone":true
    }
  ]
}
```

### Widget fields

| Field | Required | Notes |
|---|---|---|
| `id` | yes | Stable, unique. Persisted in the rig. Example `part1.fader`. |
| `kind` | yes | `fader`, `knob`, `button`, `toggle`, `label`, `xy`. |
| `label` | yes | Shown on the phone. |
| `ch` | yes for controls | MIDI channel 1–16. |
| `cc` | yes for controls | CC 0–127. Desktop assigns a free CC if the widget has none. |
| `min` / `max` | no | Raw CC range, default 0/127. |
| `invert` | no | Default false. |
| `v` | yes | Initial normalised value 0–1. |
| `color` | no | `#RRGGBB`, blended. |
| `order` | yes | Phone order; the phone may reorder locally. |
| `format` | no | `db`, `percent`, `raw`, `note`. |
| `showOnPhone` | yes | Desktop filters; only true widgets are sent. |
| `buttonMode` | buttons | `momentary` or `toggle`, default momentary. |
| `onValue` / `offValue` | buttons | Default 127 / 0. |
| `page` | no | Default 0; one page in v1. |

Rules:
- Only widgets with `showOnPhone:true` are sent.
- IDs must be unique; a duplicate makes the layout invalid.
- A widget with no `cc` is not sent unless the desktop can assign one.
- `label` is a plain string, max 48 chars.
- Max 256 widgets.

## 7. CC mapping

- Every phone-visible control has a `cc` and `ch`.
- The phone sends the CC over **USB MIDI**, exactly as its local widgets do.
- The desktop maps that CC to the widget's target (plugin parameter, gain, mute, etc.).
- The desktop sends feedback as CC over **USB MIDI** (existing feedback bus), and the phone updates the widget.
- If a widget has no CC (plugin parameter not learnable), the phone sends `set` over TCP instead; the desktop applies it and echoes `value`.
- 14-bit CC is not in v1 (7-bit only).

## 8. Value sync

- Primary path: USB MIDI CC both ways.
- Phone → desktop: CC on touch; optional `set` for no-CC widgets.
- Desktop → phone: CC feedback; optional `value` at max **20 Hz**, coalesced per `id`.
- The phone ignores incoming values for a widget while the user is dragging it; on release it adopts the host value.
- `layout.v` is the initial value; after that, CC/`value` wins.

## 9. Persistence

**Desktop**
- The widget list is part of the rig (`%APPDATA%\Surface`), including `id`, kind, label, CC, channel, colour, order, showOnPhone.
- The link token store is in Settings (`%APPDATA%\Surface`), not in the rig.
- Revision increments on any layout change.

**Phone**
- Stores the last layout and its `revision`; shows it even if disconnected (stale badge).
- Stores its own order/size overrides per page; the desktop's `order` is only the initial order.
- Keeps the local (non-synced) layout and external MIDI learn untouched.

## 10. Security

- Server binds to the LAN interface only; no cloud, no port forwarding.
- Pairing code + token.
- Rate limit: 5 bad codes per minute per IP, then 60 s block.
- No TLS in v1 (local LAN). Do not expose the port to the internet.
- The server ignores malformed lines and never echoes them.

## 11. Defaults

| Item | Value |
|---|---|
| TCP port | 47832 |
| UDP discovery | 47833 (later) |
| Protocol | 1 |
| Heartbeat | 5 s ping, 15 s timeout |
| Value rate | 20 Hz max |
| Max widgets | 256 |
| Max line | 64 KB |
| Pairing code | 6 digits |

## 12. Desktop responsibilities

- Settings → Android link: enable, port, pairing code, connected clients, **Send layout**, **Resync**, **Disconnect**.
- Build the layout from the Visual widget model, filtered by `showOnPhone`.
- Assign a CC to any visible control that lacks one, persist it in the rig.
- Start the server on launch if enabled; stop on disable.
- On layout edit: increment revision, push.
- On value change: CC feedback (USB); `value` only for no-CC widgets or initial bulk.
- On `set`: apply with the same echo suppression as CC.
- Log connect/disconnect/errors to the Surface log.

## 13. Phone responsibilities

- Settings → Desktop link: IP, port, pairing code, Connect/Disconnect, status.
- Create/replace the **synced page** from `layout`; keep the local pages.
- Send CC over USB for synced controls; `set` only for no-CC widgets.
- Update widgets from CC feedback / `value`; do not fight the user's finger.
- Persist the last layout and show a stale badge when disconnected.
- Keep external MIDI learn on local widgets.
- Never delete the user's local layout when a synced layout arrives.

## 14. Test plan

1. Pair with a wrong code → `error bad_code`, no layout.
2. Pair with the right code → `welcome` + `layout` + `layoutAck`.
3. Move a synced fader → USB CC reaches the desktop; plugin parameter moves.
4. Move the plugin parameter on the desktop → CC feedback moves the phone fader.
5. Disconnect Wi-Fi → phone keeps layout, shows stale; reconnect → `hello` with token + layout.
6. Edit a widget label on the desktop → revision increments, phone updates the label.
7. Delete a widget on the desktop → it disappears from the phone after the next layout.
8. Two widgets with the same CC → desktop warns; only one is sent, or the desktop reassigns.
9. 256-widget layout → accepted; 257 → rejected.
10. Malformed line → ignored; connection stays.

## 15. Versioning

- `protocol` is 1. A mismatch returns `error` with `code:"protocol"` and closes.
- Additive fields are allowed; unknown fields are ignored.
- A breaking change bumps `protocol` and both apps must be updated together.
