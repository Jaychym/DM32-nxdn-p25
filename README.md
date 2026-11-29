# DM32-nxdn-p25 — NXDN-P25-DM32 multimode firmware for the Baofeng DM-32UV

[![Gift the upstream developer a radio on Throne](https://img.shields.io/badge/Throne-Gift%20a%20radio-ff69b4?style=for-the-badge)](https://throne.com/lyraarsgoetia) [![Support the upstream developer on Ko-fi](https://img.shields.io/badge/Ko--fi-Support%20development-ff5e5b?style=for-the-badge&logo=ko-fi&logoColor=white)](https://ko-fi.com/lyraarsgoetia)

> **About this fork:** Jaychym's TurboScan branch adds experimental scan-speed optimizations to [lyra XE1POC's upstream project](https://github.com/donttellmeimcute/DM32-nxdn-p25). The `main` branch is kept as an upstream mirror. This English translation documents upstream functionality; the additional TurboScan changes are experimental and require hardware validation. See [Actions](https://github.com/Jaychym/DM32-nxdn-p25/actions) for this fork's builds.

**Want firmware for your radio?** The upstream developer offers to port the firmware to radios gifted through their wishlist: **<https://throne.com/lyraarsgoetia>**.

Join the upstream Telegram group: <https://t.me/+fGNVb8mR-eliYmMx>.

Open firmware for the **Baofeng DM-32UV** with **DMR, P25, NXDN48, NXDN96, M17, YSF and D-STAR**.
The VFO receives **commercial broadcast FM** above 88 MHz and below 108 MHz. To listen to **105.7 MHz**,
enter **1 0 5 7** and press **OK**. This works with **RX past bands** disabled. AM reception starts at 108 MHz.
From **66 to 88 MHz** inclusive, analog FM reception is available with 12.5 or 25 kHz bandwidth in the VFO and stored channels. Sensitivity still needs testing on the DM-32UV. Since November 17, 2026, the firmware has been built on
[RadioFoundry](https://github.com/RadioFoundry/RadioFoundry) (commit `e89121e9`), which already includes P25 and NXDN, plus
the changes from this branch in [`integration/current/base.patch`](integration/current/base.patch). It derives from
[Open25-DM32](https://github.com/tylerwatt12/Open25-DM32) (tylerwatt12). The upstream project is maintained by **lyra XE1POC**.

> Experimental firmware. Use at your own risk, transmit only on frequencies you are authorized to use, and back up your radio.
>
> **About AES-256:** for authorized commercial / Part 90 systems permitted to use encryption only. Do not use it on amateur radio bands; amateur radio communications must be in the clear, even if you are licensed.

## Digital modes

| Mode | Available in the official build |
|---|---|
| DMR | Conventional Tier II and trunked Tier III with RX and TX |
| P25 | Conventional and trunked Phase 1 with RX and TX |
| NXDN48 | 4,800 bit/s, 6.25 kHz channel, conventional and Type-C trunking |
| NXDN96 | 9,600 bit/s, 12.5 kHz channel, conventional and Type-C trunking |
| M17 | Codec 2 voice, CAN and destination selection. Experimental |
| YSF | System Fusion V/D-1, DN and VW |
| D-STAR | Simplex DV in the VFO and memories. Saving verified in software; RF tests pending |

## Programming with CHIRP

The community provides a beta driver for [PocketCHIRP](https://pocketchirp.com)
and [desktop CHIRP](https://chirpmyradio.com). Download
[`pc_dm32uv_multimode.py`](https://github.com/donttellmeimcute/DM32-nxdn-p25/issues/116#issuecomment-7207860534)
and select the **PC-DM-32UV Multimode** model. This driver version
was prepared using firmware `8ec4a85d`. Keep a backup of your codeplug before
writing to the radio.

## RSSI graph

Open **Menu → Tools → RSSI Graph** to display the signal strength in dBm of the tuned frequency,
even when the squelch is closed. **Up/Down** changes the time window between 2, 5, 10, 20 and 30 seconds.
**OK** switches between a fixed scale (−150 to −30 dBm) and automatic scaling. The fixed scale preserves a reference
when rotating a directional antenna. Gaps indicate a missing receiver reading.

## Experimental Monitor Scan and Morse

Monitor Scan sweeps a VHF/UHF frequency grid, uses RSSI to determine
when to try the decoders, and keeps the radio in receive-only mode.
You can stop on a result, listen to it, and save the frequency
as an RX Only channel. From the VFO, open the quick menu and press **#** to
open **Signals → Nearby Scan**. Select **Digital** to search for DMR,
NXDN, YSF and the other digital modes enabled in the build.

The Morse tool decodes RF envelope pulses and lets you practice
through the speaker using text, CQ, your callsign and 73. In the flasher's **Custom
Modes**, you can enable Monitor Scan, Morse or both alongside the digital
modes from Full, Multimode or DMR + FM. All three standard profiles
start with both options disabled. On-device testing is still pending.
See [configuration, validation and RF limits](docs/monitor-scan-cw.md).

## Status (November 24, 2026)

The latest installable upstream release is available under [Releases](https://github.com/donttellmeimcute/DM32-nxdn-p25/releases); the flasher synchronizes the image published by CI. Host tests are not a substitute for acoustic or RF measurements.

| Feature | Status |
|---|---|
| Base | RadioFoundry `e89121e9`, installed and booting on the upstream author's radio, plus `integration/current/base.patch`. Includes P25/NXDN TX deviation measured on the HR_C7000 (RadioFoundry #644) |
| Quick digital selectors | In the **Quick Menu**, **Code** edits NAC/RAN/DG-ID; **TG** enters the P25/NXDN group and **Dest** edits the YSF destination. Changes are temporary until the channel is saved |
| Zone scanning | **Tools › Zone Scan Speed** adjusts the wait on inactive channels down to 25 ms in the upstream firmware; digital signal acquisition time and call hang time are not shortened |
| P25/VW voice level | IMBE encoder PCM input calibrated to ×4 (12 dB), with saturation rather than overflow; host tests for gain and limits. On-air acoustic comparison pending |
| Dual watch | The third DMR row selects a layout that preserves the complete color code next to the PTT indicator; port of RadioFoundry #856 and its follow-up, with zero issues in `uiSim --layout` |
| DMon in NXDN dual watch | Each channel retains its own digital monitor setting when alternating. Monitor press and release apply to the selected slot even if the dwell switches to the other one; changing channel/VFO clears the latch. Host regression with two NXDN96 channels, 500 alternations and a B→A switch between press/release. The noise in [#65](https://github.com/donttellmeimcute/DM32-nxdn-p25/issues/65) still needs an acoustic test on the radio |
| YSF | V/D-1, DN and VW, DG-ID, Group/CQ destination and callsign metadata. RX selects AMBE or IMBE according to the received `DT`, even if TX is set to a different mode, and restores the TX path afterward; cross-mode host regression with PCM frames and PTT. Pi-Star/radio confirmation remains pending in [#64](https://github.com/donttellmeimcute/DM32-nxdn-p25/issues/64) |
| DMR ARC4 | Motorola Enhanced Privacy (ALG `0x21`, 5-byte key) for TX/RX and late entry. Host tests and [a user's interoperability report](https://github.com/donttellmeimcute/DM32-nxdn-p25/issues/28#issuecomment-7068964195) |
| NXDN96 on the air | DSD+ synchronizes and decodes NXDN96 calls from this firmware (November 18, 13:45: TG 91, RID 321, RAN 22, with voice frames flowing) |
| NXDN48/NXDN96 Type-C trunking | **New** (`nxdn-trunking.patch`). An NXDN channel with *Trunking* enabled (or the NXDN VFO) camps on the control channel (its RX frequency), decodes CAC and follows `VCALL_ASSGN` assignments for its group, all-calls and calls to its unit ID (or all groups). **With TX**: it registers (`REG_REQ`) and requests a voice channel with PTT (`VCALL_REQ`, Long CAC on the channel's TX frequency); once assigned, it transmits RTCH on the voice channel's input frequency. Frequencies use DFA (`SITE_INFO`, OFN/IFN) or a linear plan of base + channel number × spacing. **Radio**: *Trunking* row (Off/Group/All groups) in the channel editor and tile 9 *Trunk* in the NXDN VFO quick menu (`?` when not registered, `*` on a voice channel). **Web CPS**: Trunking, All groups, plan base and spacing. Host tests cover CAC and Long CAC, registration, requests, queuing, rejection, grants and UI flows. CAC encoding matches DSD-FME; Long CAC and messages follow SDRTrunk. **Not tested against a real NEXEDGE/Type-C site**: use only on an authorized system. Details in the patch's `docs/spec/nxdn-trunking.md` |
| NXDN TX | KN4SWB's service monitor measured 19.3% FSK error and 993 Hz symbol deviation (nominal 1050 Hz) at 441.1125 MHz. **All-call ported:** a channel without a talkgroup now transmits to the all-call destination (`e6c105f`, `fix_dst()` in the NXDN engine, with host test). **40 Hz not portable:** the candidate fix (`d30230a`, `.flat_tx_hpf_hz = 40` in the old series' flat audio tap) has no equivalent in this build — NXDN TX uses the HR_C7000's native 4FSK engine and TX RAM carries symbols, not audio, so there is no high-pass filter to pre-compensate (`3e83541`, documented in `docs/spec/nxdn.md`). Gain and deviation are unchanged. KN4SWB's follow-up measurement is pending |
| Per-channel mode | **Mode** row on each channel with FM, AM, DMR, P25, NXDN 4800, NXDN 9600, YSF, M17 and D-STAR |
| AM | Dedicated receive-only AM channel type on any frequency the receiver can tune (e.g. airband) |
| Extended reception | Enabled by default. RX only outside the TX bands |
| Digital Monitor (DMon) | On P25 and NXDN: hears calls from any group, NAC or RAN on the channel. The popup follows the state published by the radio; `uiFlowTest` exercises the actual radio→UI sequence |
| DMR AES-256 | Motorola format (FID `0x10`, ALG `0x25`, key ID 1–255). Compatible in both directions with stock DM-32UV firmware for group calls, on simplex and through a repeater, according to [on-air tests of `01da5d26`](https://github.com/donttellmeimcute/DM32-nxdn-p25/issues/40#issuecomment-7021512953) |
| P25 AES-256 | TIA-102.AAAD-A format (ALGID `0x84`, 16-bit KID). The keystream matches OP25 for a reference key and MI. **Not tested against Motorola or another manufacturer's radio** |
| NXDN AES-256 | NXDN TS 1-D standard format (cipher 3, KID 0–63, VCALL_IV). Matches all 32 standard test vectors bit for bit. Late entry: decrypts from the next session (up to 1.3 s). **Not tested against Icom or Kenwood** |
| DMR Tier III | Mobile station, enabled by default (`CONFIG_DMR_TRUNK`, `CONFIG_DMR_TRUNK_TX`): control channel, registration, group and private calls, short data (RadioFoundry). Not tested on a real system |
| P25 trunking | Phase 1, enabled by default (`CONFIG_P25_TRUNK`): control channel, call following and **trunked TX** (registration, affiliation, PTT voice channel request) when the channel permits TX, has a unit ID and TG, and the system is not *listen-only* (RadioFoundry). Not tested on a real system |
| Motorola-style talk permit tones | DMR: MOTOTRBO chirp (four quick notes). P25 and NXDN: ASTRO 25 permit tone (three 910 Hz beeps) before transmitting. Disable in Settings › Sound › Talk Permit Tone. The first DMR PTT after NXDN, FM or P25 no longer transmits without voice: on its first block, voice reclaims the speaker path left on by the permit tone (fix 0043 was lost during the base change; `3f1c173`, covered by host `ambeVoiceTest`). **On-air confirmation pending** for that first PTT |
| APRS, GPS, hotspot | KISS TNC uses the programming cable at 115200 baud with **Tools → APRS → KISS on USB**. To receive AX.25, tune the configured APRS frequency in FM. AFSK TX separates the analog microphone from the tones and RX releases audio before leaving the APRS channel. Validated in software; physical testing of this build is pending |

## Base change: what is lost and what to do

The previous version (`ce281744`) was a series of patches against an older RadioFoundry base. This version replaces it.
The following changes apply for now:

| Before | Now |
|---|---|
| Four AES keys in EEPROM (`0x7C00`) and per-channel key in byte `0x32` | Keys are stored in the codeplug keyring (web CPS, Radio tab). **Reload your keys** after updating and review channels that used AES |
| P25 Phase 2 (TDMA) | Not available. (P25 trunked TX returned with the current base: see the status table) |
| Per-channel DMR AES-256 (byte `0x32`) | Per-channel selection in the editor and on the radio. **Radio Default** uses the general privacy setting |
| Pink theme, free-text DMR messages | The pink theme returned as the Kawaii layer (`CONFIG_UI_KAWAII`, `7c972f0`): light pink theme throughout the UI and a startup image. Free-text DMR messages from the old series remain absent; this base includes RadioFoundry's DMR SMS/TMS |

On the upstream author's radio, updating from the previous version preserved channels and calibration. Always make the backup
offered by the flasher. The old patch series remains in `integration/radiofoundry/` and `docs/` for historical reference; it is no longer built.

## Hotspots, repeaters and other radios

The **TX** NAC/RAN must match the other equipment; Pi-Star uses NAC 293 and RAN 1. NXDN 4800 is Icom's “VN”
(6.25 kHz). If the hotspot needs an offset of several hundred Hz, adjust the radio under **Settings › Advanced › Frequency adjustment**.

To change the group without editing the codeplug, open **Quick Menu › TG** on a P25 or NXDN channel and enter the ID using the keypad or arrows; on YSF, **Quick Menu › Dest** edits the destination callsign. **Quick Menu › Code** changes NAC, RAN or DG-ID depending on the mode. These values are temporary; use **Save Channel** to retain them.

### DMR AES-256 with stock firmware

1. In Baofeng CPS, open **Digital Encrypt Systems** and check the 32-byte **AES256** key and its number in the **Encryption ID** column. Use the full 64-character hexadecimal value from the key editor. The grid may hide the first eight characters.
2. In the web CPS, open **Radio → AES-256 Keys**, enter the same value for **DMR** with that **Key ID**, and select it on each channel that uses it. For example, a key on row **No. 1** with **Encryption ID 4** must be entered as **ID 4**.
3. Save the codeplug and verify a call in each direction with the same group, CC and slot. Both radios must use AES-256 for this procedure. For AES-128, select **DMR AES-128** and a 32-digit hexadecimal key on both radios ([#47](https://github.com/donttellmeimcute/DM32-nxdn-p25/issues/47)). **ARC4** uses a 5-byte Motorola DMR key ([#28](https://github.com/donttellmeimcute/DM32-nxdn-p25/issues/28)).

The factory backup importer requires keys to be re-entered and assigned manually. The location of **Encryption ID** in the `.data` file has yet to be confirmed. [Interoperability and backup format report](https://github.com/donttellmeimcute/DM32-nxdn-p25/issues/42)

In DMR, AES protects voice. SMS/TMS and LRRP data are transmitted in the clear. Source and destination identifiers, including the talkgroup, and the position sent as GPS Info remain visible in signaling. [Data encryption tracking](https://github.com/donttellmeimcute/DM32-nxdn-p25/issues/70).

## Installation

**Selecting an AES-256 key per channel.** Load your keys under **Radio → AES-256 Keys** in the
web CPS. Open a conventional DMR, P25 or NXDN channel and select the ID in its AES-256 field.
You can also select it with the arrow keys under **Channels → Edit Channel → AES-256 Key** on the DM32
and hold **OK** to save. Each mode shows the IDs from its keyring. DMR allows **Radio Default**,
which uses the general privacy configuration. P25 and NXDN allow **Disabled**.

1. Use the **web flasher**: <https://donttellmeimcute.github.io/dm32-web-cps-flasher/> (desktop Chrome or Edge, Web Serial), or download the codec-free `.bin` image from the latest [upstream release](https://github.com/donttellmeimcute/DM32-nxdn-p25/releases). The flasher receives the version published by CI; if it still shows the previous version, wait for synchronization or download the `.bin` directly from GitHub.
2. Put the radio in update mode: with the radio off, hold **PTT + SK1** while powering it on (green LED).
3. The flasher makes a backup, extracts the AMBE codec from your own radio (or the stock firmware file you select), and installs it alongside the firmware.

**About AMBE:** the AMBE+2 codec (DMR and NXDN voice) belongs to DVSI and Baofeng. **It is not distributed here**: neither the release nor the repository contains it. It only passes between your radio, your files and your browser. FM, AM and P25 (open IMBE) work without it; DMR and NXDN require your radio's codec.

If you need the original file, Baofeng provides the [official DM-32UV v1.01.048 firmware (ZIP)](https://baofeng.s3.amazonaws.com/Baofeng_DM-32UV_Firmware_v1.01.048.zip), linked from its [downloads page](https://www.baofengradio.com/pages/download). The flasher recognizes this ZIP in the stock firmware selector. There is no standalone AMBE download hosted by this project. The [DVSI public license, section 2.3](https://www.dvsinc.com/papers/DVSI%20End%20User%20Product%20Liceanse%20Agreement.pdf), requires written consent to distribute its software to third parties; the project does not have that permission.

## Experimental D-STAR DV

Select **D-STAR** under **Channels → Edit Channel → Mode** and hold **OK** to save.
In the VFO, select it under **Quick Menu → Mode**. In the [web CPS](https://donttellmeimcute.github.io/dm32-web-cps-flasher/codeplug/),
open a channel, select **D-STAR** under **Mode**, and write the codeplug. For NXDN, the editor's **Rate** option lets you
choose 4800 or 9600 bit/s.

Configure your callsign under **Settings → My Radio → Radio Name**. For an external hotspot,
configure `RPT1` and `RPT2` in the D-STAR channel in CPS. For simplex, set the same RX and TX frequency.
See [how to configure D-STAR and test echo](docs/dstar-experimental.md#external-hotspot).

## Building

Linux (or WSL) with the C-SKY toolchain (`tools/bootstrap_toolchain.sh` and `tools/bootstrap_newlib.sh`, see [docs/build.md](docs/build.md)):

```sh
python3 tools/build_current.py      # build/current: RadioFoundry e89121e9 + integration/current/*.patch
make -C build/current/tests/host voiceCipherTest nxdnEngineTestAes p25EngineTestAes
```

The image is written to `build/current/build/dm32/rfoundry_dm32.bin`. Encryption details: `docs/spec/air-encryption.md` inside the `build/current` tree.

The flasher offers **Full**, **Multimode** (FM, DMR, P25, NXDN and YSF) and **DMR + FM**. All three retain APRS.
To build one of these, use `--variant full`, `--variant multimode` or `--variant dmr-fm`. Reduced variants
are written to `build/current/build/dm32-<variant>/rfoundry_dm32.bin`.

For a custom combination, repeat `--without` for each module you want to omit. For example,
`python3 tools/build_current.py --without m17 --without dstar`. Available modules are listed with `--help`.
Omitting P25 also omits D-STAR. Omitting P25, NXDN and YSF also omits M17.
MDC-1200 uses the APRS AFSK modulator and is omitted when APRS is disabled.
Install the image using **Use my own firmware build** in the flasher.

The default DM-32UV build disables the HTTP status server and DMR SFR repeater to reclaim RAM.

The versions offered by the flasher include bench TX from 220 to 230 MHz using manual PTT in narrow FM.
The firmware limits drive and checks PLL lock. Use a 50 Ω dummy load to measure RF
output. The local `--bench-tx-1p25m` option produces a bench-named image in
`build/current/build/dm32-bench-1p25m/rfoundry_dm32.bin`.
The PA is outside its factory-calibrated range in this band. In Mexico, the CNAF allocates 220 to 225 MHz
to the amateur service and, from 225 MHz onward in this range, to fixed and mobile services. [National Frequency Allocation Table](https://www.ift.org.mx/sites/default/files/c-erro-06-cnaf_06-22_version_accesible.pdf)

If you use `--tree`, choose a dedicated, empty directory the first time. When rebuilding in that directory,
the tool resets the base commit and deletes untracked files outside `build/`.

**Automated builds and releases:** each commit to upstream `main` runs the host tests and publishes the
codec-free variants, their manifests and `SHA256SUMS` together in a release. It then requests flasher synchronization if
`FLASHER_TOKEN` is configured. The workflow uses source code and the C-SKY toolchain.

### Building TurboScan in this fork

Open [Firmware — GitHub Actions](https://github.com/Jaychym/DM32-nxdn-p25/actions/workflows/firmware.yml), select **Run workflow**, choose the `turbo-scan` branch, and optionally enter a version name. Download the resulting firmware artifact from the completed run. Use the matching codec-free `.bin` with **Use my own firmware build** in the web flasher. Back up your radio first.

## Support the upstream project

Want support for another radio? The upstream author offers to develop firmware for radios gifted through their wishlist:
**<https://throne.com/lyraarsgoetia>**

You can also support development of the firmware and flasher on Ko-fi: **<https://ko-fi.com/lyraarsgoetia>**

Supporting the author on Ko-fi or gifting a radio supports their development time. The firmware is free and open source (GPL-3.0-or-later): support does not purchase firmware, early access or the AMBE codec. AMBE is not distributed here and still comes from your own radio.

## Credits and license

- Original **Open25-DM32**: tylerwatt12 (KD8ZMM). You can support their work on [GitHub Sponsors](https://github.com/sponsors/tylerwatt12?metadata_project=open25-dm32) or [Ko-fi](https://ko-fi.com/kd8zmm).
- **RadioFoundry**: The RadioFoundry Authors (MIT; notices preserved in the patch).
- Mode row with AM, extended reception, DMon on P25/NXDN, AES-256 on DMR/P25/NXDN, Motorola-style talk permit tones and the
  earlier patch series: **lyra XE1POC**.

The project is distributed under [GPL-3.0-or-later](LICENSE) unless a file specifies otherwise (RadioFoundry code is MIT). Source provenance: [docs/licenses.md](docs/licenses.md).

---

## Summary

Open firmware for the Baofeng DM-32UV with DMR (Tier II and Tier III), P25 Phase 1, NXDN48/NXDN96,
M17, YSF (V/D-1, DN and VW), D-STAR DV simplex, FM and AM receive. D-STAR is available in the VFO and stored
channels. M17 and D-STAR are experimental. The build includes AES-256 voice on DMR (Motorola layout, verified with stock DM-32UV firmware), P25
(TIA-102.AAAD-A layout, matches OP25's keystream) and NXDN (matches the NXDN TS 1-D test vectors), plus Motorola ARC4 on DMR. Since 2026-11-17 it builds on [RadioFoundry](https://github.com/RadioFoundry/RadioFoundry)
(`e89121e9`) plus `integration/current/*.patch`; the old patch series no longer builds. Quick Code/TG/Dest selectors cover P25, NXDN and YSF. YSF RX follows the received VW/AMBE data type and restores the configured TX voice path (host-tested); Pi-Star and on-radio confirmation remain open in [#64](https://github.com/donttellmeimcute/DM32-nxdn-p25/issues/64). The dual-watch DMR row keeps the complete color code beside the PTT pill (RadioFoundry #856). Motorola-style talk permit tones. DMR PCM recovery after NXDN/FM/P25 is host-tested (`3f1c173`); hotspot wake-up and on-air confirmation remain open in [#62](https://github.com/donttellmeimcute/DM32-nxdn-p25/issues/62). DSD+ decodes NXDN96 calls from this firmware (18 Nov: TG 91, RID 321, RAN 22). A talkgroup-less NXDN channel now transmits all-call (`e6c105f`). The 40 Hz NXDN TX pre-compensation (`d30230a`) has no equivalent in this build — NXDN TX goes through the HR_C7000 native 4FSK slot engine, not an audio path — so it was documented as not portable (`3e83541`), not ported. The current build supports P25 Phase 1 trunking TX. Reload AES keys when migrating from the older patch series. The pink theme is back as the Kawaii layer (`7c972f0`). Releases ship the image **without** the proprietary AMBE
codec; the [web flasher](https://donttellmeimcute.github.io/dm32-web-cps-flasher/) takes it from your own radio.
DMR AES-256 group calls were verified over the air in both directions with stock Baofeng DM-32UV firmware, on simplex and through a repeater. In Baofeng CPS, **Encryption ID** is the on-air key ID. Use that ID and the same full 32-byte key when entering the key manually in the web CPS. [Interoperability report](https://github.com/donttellmeimcute/DM32-nxdn-p25/issues/42)

DMR AES protects the voice payload. SMS/TMS and LRRP data are transmitted in the clear. Source and destination IDs, including the talkgroup, and location sent as GPS Info remain visible in DMR signaling. [Packet data encryption tracking](https://github.com/donttellmeimcute/DM32-nxdn-p25/issues/70).

GPL-3.0-or-later, RadioFoundry code MIT.

**MDC-1200 ID on FM channels:** an FM channel can send its 4-digit hex unit ID when a transmission starts,
ends or both, and can decode the IDs it receives (shown under the signal meter, then as the last ID heard). The settings
are per channel (ID type, Send ID, Own ID, Decode IDs on the radio; the web CPS and CSV carry the same fields). It is
three patches on top of the others, `integration/current/mdc1200-ptt-id.patch`, `mdc1200-decode.patch` and
`mdc1200-editor.patch` (firmware only for the first two; the third changes only `site/`), and off unless built with
`CONFIG_MDC1200=y`. `tools/build_current.py` builds it in by default; `python3 tools/build_current.py --no-mdc1200` leaves it
out. Tested on a DM-32UV against Motorola and Kenwood radios.

**Support the upstream author:** want firmware for another radio? Gift one from their wishlist to help them port it:
<https://throne.com/lyraarsgoetia> · Support development on Ko-fi: <https://ko-fi.com/lyraarsgoetia>
Donations support development time. The firmware is free (GPL-3.0-or-later): supporting does not buy the firmware, early access, or the AMBE codec, which is not distributed here and still comes from your own radio.

### Optional PINs on the DM-32UV

Under **Settings → My Radio**, you can enable each protection separately. Both are disabled by default.

- **Power-on PIN.** Choose four digits. The radio requests them before starting normal operation. If you already used a six-digit PIN, it will continue to work after updating. When you change it, the new PIN will be four digits.
- **CPS read PIN.** Choose six digits. When you click **Read from Radio** in the compatible web editor, enter them on the computer. Changing or removing this PIN requires entering the current PIN on the radio. To write or use an older CPS while protection is enabled, unlock programming from the radio.
