# mac-backport / backport-toolkit

**Modern toolchains and apps, built natively from source on OS X 10.9 Mavericks — as a MacPorts overlay.**

Old Intel Macs are still great machines. Apple stopped updating them, and most modern
software stopped building for them. This repository is a [MacPorts](https://www.macports.org)
ports overlay plus the know-how to bring them forward again: a current compiler, current
language runtimes and current apps — built from source on the Mac itself, running
**natively** on 10.9.5 (no `DYLD_INSERT_LIBRARIES` tricks in the end result).

| Area | Ports in this overlay |
|---|---|
| Compiler | `llvm-22` / `clang-22` (+ `llvm-19`, `llvm-21` history), `macports-libcxx` (libc++ 22 runtime) |
| 10.9 shim | `legacy-support` (MacportsLegacySupport with extra 10.10–10.15 APIs) |
| Languages | `rust` 1.95 + `cargo` (self-hosting), `rust-backport`, `go-1.27`, `nodejs26` |
| Tools | `gh`, `ripgrep`, `util-linux`, `codex`, `claude-code` (10.9 override) |
| Libraries | `libtailscale` (Tailscale/tsnet embedded in a program, static) |
| Apps | `mpv` / libmpv 0.41, `tailscale`, `firefox-x11` (ESR, GTK3/X11, WIP), `zathura`, `rustdesk-mavericks` |

## Main use case: Sofa

My main reason for all of this is **[Sofa](https://github.com/robertkleinschuster/sofa)** —
a native smart-TV app that turns an old iMac into a web TV, operated with the little
Apple Remote. Sofa is built with this overlay - a modern toolchain (clang-22), a current
libcurl/OpenSSL, `mpv`/libmpv for VP9/AV1 and a Firefox for its YouTube engine - and ships as a
self-contained DMG: users install nothing from here.

[![Sofa on an old iMac: home screen with YouTube, ZDF, ARD, ORF ON and media.ccc.de](https://raw.githubusercontent.com/robertkleinschuster/sofa/master/docs/screenshots/home.jpg)](https://github.com/robertkleinschuster/sofa)

Download: [Sofa releases](https://github.com/robertkleinschuster/sofa/releases/latest).

## Bootstrap a fresh 10.9 Mac

Requirements: OS X 10.9.5 (x86_64), Command Line Tools, MacPorts 2.12+ (Mavericks pkg).

```sh
sudo port -n install git
git clone https://github.com/mac-backport/backport-toolkit.git ~/backport-toolkit
~/backport-toolkit/setup-local-ports.sh          # ports/ into sources.conf + binary package site + key
sudo port -n install legacy-support              # the one 10.9 shim
sudo port -n install clang-22                    # modern compiler
~/backport-toolkit/bin/apply-clang-backport-cfg.sh
sudo port -n install macports-libcxx             # libc++ runtime matching clang-22
sudo port -n install go-1.27 rust                # then whatever you need: gh, mpv, nodejs26, ...
```

- **Binary packages:** the big ports (clang-22, llvm-22, rust, go-1.27, nodejs26, mpv, ...)
  are published as signed MacPorts archives in
  [mac-backport/packages](https://github.com/mac-backport/packages/releases) — one release
  per port. `setup-local-ports.sh` adds that site to `archive_sites.conf` and
  a root-owned copy of [`keys/mac-backport-archives.pem`](keys/mac-backport-archives.pem)
  (`/opt/local/etc/macports/keys/`) to `pubkeys.conf`, so
  `port install` downloads instead of compiling for hours (and still builds from source when
  no matching archive exists). Maintainers publish with `bin/publish-archives.sh <port>...`.
- **Updates:** `ports/` lives in a git checkout, so `sudo port selfupdate` runs
  `git pull --rebase` + `portindex` on its own. Upgrade single ports with
  `sudo port -n upgrade <name>` — avoid `port upgrade outdated` (dependency cascades).
- **Distfiles:** upstream sources are fetched from upstream (checksums identical);
  generated ones (Go vendor tarballs, prebuilt bundles) are assets of the
  [`distfiles` release](https://github.com/mac-backport/backport-toolkit/releases/tag/distfiles).
- **Rules of the game:** [`DOCTRINE.md`](DOCTRINE.md) — native via Portfiles, minimal
  documented patches over upstream, one shim (legacy-support), clean compilers.
  Detailed notes (German): [`docs/toolkit-notes.de.md`](docs/toolkit-notes.de.md).

## Helpers

- `bin/diagnose-symbols.sh <binary>` — which symbols a binary needs that 10.9 (or the shim) lacks.
- `bin/apply-clang-backport-cfg.sh` — the 10.9 clang config (availability off, `TARGET_OS_OSX`, aligned new, libc++ path).
- `bin/update-system-trust.sh` — refresh system root certificates.

## Inspiration & thanks

- **[Mavericks Forever](https://mavericksforever.com)** — the community keeping 10.9 alive;
  their libSystem wrapper and tooling showed what is possible and still power parts of
  the `claude-code` port.
- **[Mavergreen](https://github.com/Mavergreen)** ([recaulk](https://github.com/Mavergreen/recaulk)) —
  the successor project around modern binaries on Mavericks.
- The [MacPorts](https://www.macports.org) project and the
  [legacy-support](https://github.com/macports/macports-legacy-support) maintainers.

Each port keeps its upstream license; the patches here follow the license of the patched project.
