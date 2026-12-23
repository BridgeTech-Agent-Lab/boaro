# Third-party notices and licensing

BoarO project-owned source is available under the Mozilla Public License
Version 2.0; the complete text is in the repository `LICENSE` file. This
document identifies the separate upstream and third-party components included
in the source tree or selected by the build. Review the complete upstream
license files at the pinned revisions before redistributing a source tree or
firmware package.

This document is a project guide, not legal advice.

## Project-owned application and framework

The BoarO application, reusable framework files, Foundation snapshot, tools,
and project documentation identify their applicable license in their SPDX
headers or repository `LICENSE`. Preserve those notices and make corresponding
modified source files available under the MPL-2.0 when distributing a modified
version.

## `fm1-base`

The current foundation is built from:

- Project: [`charlesvestal/fm1-base`](https://github.com/charlesvestal/fm1-base)
- Revision: `4860f8cd8ae671a8f69cccf279fbc1c2dc475680`
- License: MPL-2.0, applied file-by-file
- Licensing details: [`LICENSING.md`](https://github.com/charlesvestal/fm1-base/blob/main/LICENSING.md)
- Notices: [`NOTICE`](https://github.com/charlesvestal/fm1-base/blob/main/NOTICE)

`fm1-base` states that an application built on its MPL-2.0 platform may use a
different license. That does not remove the obligations attached to platform
files that are copied or modified.

### Vendored browser installer modules

The unstyled BoarO installation page vendors three unmodified Web MIDI modules
from the same pinned revision:

- `web/vendor/fm1-base/fm1ota.js`
- `web/vendor/fm1-base/fm1pkg.js`
- `web/vendor/fm1-base/fm1ports.js`

Their SPDX headers and source notices are retained. See
`web/vendor/fm1-base/NOTICE.md` for the revision and source link. The BoarO
wrapper in `web/boaro-installer.js` is separate project code and does not call
the upstream optional m-bootloader installer.

## Recursive board support

The build checks out the `felucca-bsp` submodule recursively. Keep its source,
copyright, and license notices with any source distribution. Do not replace
the pinned submodule with an unreviewed revision while claiming reproducible
builds.

## Foundation Library

BoarO also selects the reusable Foundation Library at:

- Project: [`BridgeTech-Agent-Lab/foundation-library`](https://github.com/BridgeTech-Agent-Lab/foundation-library)
- Revision: `6406621c7b11a77baeb28bceececcbe3f3942a43`
- Baseline release: `foundation-library-v0.1.1`
- License: MPL-2.0

The selected Discontinued OD and Baseket Balls headers are copied into the generated
FM-1 build tree. Preserve their SPDX notices and the Library source revision
when redistributing a modified BoarO build.

## Components relevant to the current Foundation build

The current workflow builds with `--no-ble` and does not enable Ableton Link,
Wi-Fi, or the optional Bluetooth stacks. Future product configurations may
bring in additional obligations:

| Component or feature | Licensing concern |
| --- | --- |
| Ableton Link | GPL-3.0-only when enabled; the resulting firmware’s licensing must be reviewed before distribution. |
| JieLi SDK artifacts | Separate vendor/Apache-2.0 notices apply to SDK files selected by the build. They are fetched as build inputs rather than committed here. |
| Bluetooth/Wi-Fi optional stacks | Each selected stack and its dependencies retain their own notices and license conditions. |
| Barlow and other fonts | SIL Open Font License notices apply to included font assets. |
| FatFs / SD support | FatFs carries its own BSD-style license when that feature is enabled. |
| m-bootloader materials | Retain the applicable MIT notice if those materials are redistributed. |

Do not enable an optional feature merely because it builds; review its
licensing and update the release notices first.

## Redistribution checklist

For a source or firmware release:

1. State the exact `fm1-base` and `felucca-bsp` revisions.
2. Preserve upstream SPDX headers, `LICENSE`, `NOTICE`, and component notices.
3. Identify which optional features were enabled.
4. Provide the corresponding modified Foundation source and reproducible build
   instructions as required by the applicable licenses.
5. Include the firmware SHA-256 and do not imply endorsement by upstream
   contributors, M-VAVE, JieLi, or any referenced instrument manufacturer.

BoarO is a project name for our own instrument. References to classic
instruments or manufacturers describe design targets and do not imply
affiliation or endorsement.
