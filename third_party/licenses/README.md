# Third-party license texts

These files are convenience copies of license texts for the third-party
components used by the current NSBridge OHOS reference build.  They are not
vendored source trees.  The component versions and usage notes are in
[`THIRD-PARTY-NOTICES.md`](../../THIRD-PARTY-NOTICES.md) and
[`docs/BUILD-OHOS.md`](../../docs/BUILD-OHOS.md).

Included texts:

- SDL3 and SDL_image top-level licenses (zlib license).
- curl, FFmpeg (LGPL v2.1+ with the GPL options left disabled), OpenAL Soft
  (plus its bundled fmt and pffft notices), FreeType, GLM, GLI, GameSpy SDK,
  LZHL/LZH-Light, zlib, and the DXVK native headers.
- Source Han Sans SC's SIL Open Font License and font notice.
- The consolidated LLVM Project notice shipped with the HarmonyOS native SDK,
  which covers libc++.

Some dependency source trees contain additional third-party code with its own
notices (for example, SDL_image's optional image codecs and SDL3's bundled
platform modules).  A future binary release must regenerate and verify the
notices for the exact build configuration; this directory does not claim to be
an exhaustive BOM for every possible configuration.
