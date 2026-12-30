# DialSoft DialChat 2.6 DOS and 2.6a NT: HANDOFF (2026-12-23)

**Status: both byte-identical.** Clean rebuilds, `cmp -s` exit 0 against fresh extractions.

| | Built file | Size | SHA-256 (built = released) |
|---|---|---|---|
| DOS | `dos/DIALCHAT.DLL` | 111,253 | `f0b33946a2758c07932fd9072aa98d29e0baad96bf6a2ad235d153fbcbdfc283` |
| NT | `nt/out/dialchat.DLL` | 73,728 | `fe5cc838e72482a180894070465a549f47605a2ff45529b21c7604b098c59a97` |

    cd dos; python3 build.py && python3 compare.py     # deletes work/ first; compare exit 0 = identical
    cd nt;  python3 build.py                           # deletes ref/, obj/, out/, .wine/ first; exit 0 = identical

**Checked again 2026-12-23 17:13 by a second session**, no source changed: all products and `nt/.wine` deleted, both rebuilt,
then `cmp -s` against copies extracted separately from the archives: exit 0 for both. The NT build was then repeated twice from
nothing, since one byte of it depends on compiler memory (see below): identical each time. The archives' hashes did not change.

Neither DLL was run on a BBS. Nothing outside this directory was changed, nothing was committed.

## Which releases

From `MAJORBBS-WORLDGROUP/2 Modules/Chat & Teleconference/DialChat/`, only read:

- **NT:** `DialChat 2.6a NT [928b58].zip` > `DATA.Z` (InstallShield 3) > `DIALCHAT.DLL`, linked 1999-10-07 17:57:24.
  The newest NT build there. It names DialSoft and v2.6a; there is no Elwynor text in it.
- `DialChat 2.6a NT [a0aa0b].zip` is a damaged copy (bad CRC in `_SETUP.LIB` and `DATA.Z`).
- `DialChat 2.6 NT.zip` holds an older DLL (1997-07-14, SHA-256 `348ce828af03c6f7...`). Not rebuilt.
- **DOS:** `DialChat 2.6 DOS.zip` > `DIALCHAT.ZIP` > `DIALCHAT.DLL`, 1997-07-15. `DIALCHAT.30` and `DIALCHAT.625` beside
  it are builds for other hosts. Not rebuilt.

## Files

- `DIALCHAT.C`, `DIALCHAT.H`: the module. `DIALXLT.C`: a unit of its own in both versions. `DIALMSG.H`: message numbers.
- `ACTIVATE.C`: the activation check, included by `DIALCHAT.C`. **Do not print or publish it.** DOS and NT differ.
- `dos/`: `DATUTILS.C` is compiled from the Worldgroup 2.00 SDK, not copied here.
- `nt/vendor`: Worldgroup 3 NT headers and import libraries, as in `../dialsoft-control-40-nt`.
- The DLLs, `ref/`, `obj/`, `out/` and `work/` are vendor files or made from them.

## Toolchain

- **DOS:** Borland C++ 4.52 BCC with the SDK's `MAKDLL.CFG`, TLINK 7.00, in dosbox-staging. Link order: C0PHDLL; DATUTILS,
  DIALCHAT, DIALXLT; PHAPI, GALIMP, GMEIMP, GSBLIMP.
- **NT:** Borland C++ 5.0, `BCC32 -c -w -w-pro -w-sig -w-par -3 -a8 -WM -D_RTLDLL -DGCWINNT -d -K -k-`, then
  `TLINK32 -Tpd -ap -c -m -V3.10` with cw32mti, import32, galgsbl, wgserver; that order gives the import order.
  Wine prefix `nt/.wine`, `winemenubuilder.exe=d`; libfaketime supplies the link time. Nothing is changed after the link.

## Read before editing the NT source

**One byte of a comment in `nt/src/DIALCHAT.H` decides code.** BCC32 5.0 does not set the alignment of a local `char x[3]`;
it uses what is left in memory, here a byte of a header read earlier. The original has `text` in `config_done` at
`ebp-0xff`, which needs that byte to be 0xFE, the square of code page 437.

- With the present includes the byte is at offset 3973 of `DIALCHAT.H`, in the row of squares over "who sees a line".
- Keep the file in code page 437 with LF line ends, keep the order of the includes, and keep the text before that row the
  same length (the row allows some movement).
- If the frame of `config_done` changes, search again for the byte: mark parts of the headers and see which one moves
  `text`.
- `build.py` gives the tools drive letters (`W:`, `I:`, `B:`), since path lengths also move the byte.
- That the vendor's header had such a character is an inference: every leaked value traced was header text. The comment
  itself, and its place, are ours.

## What decided the rest

- NT and DOS share nearly all code; what one version left open, the other settled.
- `return`/`break` instead of `else`: the DOS optimiser leaves a dead jump for each join, so the shape is visible.
- `cond ? (a = x) : (b = y);` as a statement, `register int i` in `talk_key`, and `random(2)` in `replace`.
- `config.options` is signed in NT, unsigned in DOS.
- `dfaSpare`: four unused bytes in the data of both; its name and type are ours.

## Differences between the versions

- NT adds `/logonmsg`, `/logoffmsg` and their editor, and `logit` (`dial.log`), which nothing calls.
- **DOS only:** `leave()` can mail a system notice (system name, addresses, phones) to `INT:dialsoft@jungle.net`: from a copy
  without a code after 14 days, or on the first day. This is the vendor's behaviour, kept as it is.
- `every_2seconds` in DOS counts with the host's `usrnum` itself.

The match proves code and data, not names, comments or layout.
