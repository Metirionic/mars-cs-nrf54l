# Changelog
All notable changes to this project will be documented in this file. See [conventional commits](https://www.conventionalcommits.org/) for commit guidelines.

- - -
## [v1.21.4](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.21.4) - 2026-12-21
#### Bug Fixes
- extract shared segger console configurations - ([b37b12a](https://github.com/Metirionic/mars-cs-nrf54l/commit/b37b12ab271a9b8a753299d84d6b293e35a1898c)) - Tim Taubert

- - -

## [v1.21.3](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.21.3) - 2026-12-21
#### Bug Fixes
- calculate timing budget dynamically - ([4a64498](https://github.com/Metirionic/mars-cs-nrf54l/commit/4a644981c5ae4d48070786796cad7bc9008abd3c)) - Tim Taubert

- - -

## [v1.21.2](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.21.2) - 2026-12-08
#### Bug Fixes
- disable cs test - ([b28d63a](https://github.com/Metirionic/mars-cs-nrf54l/commit/b28d63aaa76a148732628a6acd97b01742c7752e)) - Belal Al-Qudsi

- - -

## [v1.21.1](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.21.1) - 2026-12-01
#### Bug Fixes
- (**cs**) accept empty RAS antenna-path masks for Mode 1 - ([c2a558e](https://github.com/Metirionic/mars-cs-nrf54l/commit/c2a558eabfcc2496aea7dabe368c61dd8b4323a9)) - Johannes Guertler

- - -

## [v1.21.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.21.0) - 2026-11-24
#### Features
- use simplified serialization interface - ([73b6c4d](https://github.com/Metirionic/mars-cs-nrf54l/commit/73b6c4d8883eeda39b32ad822a1d1818bf998a8e)) - Tim Taubert
#### Documentation
- clean-up documentation - ([fc7f67d](https://github.com/Metirionic/mars-cs-nrf54l/commit/fc7f67da239c82deed2bbe624e6d6e54334f5057)) - Tim Taubert

- - -

## [v1.20.3](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.20.3) - 2026-11-19
#### Bug Fixes
- propagate initiator setup failures and bound setup waits - ([d6b3758](https://github.com/Metirionic/mars-cs-nrf54l/commit/d6b37580f2aeb7f76783e1cf0ec58ad8e86cb84f)) - Tim Taubert

- - -

## [v1.20.2](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.20.2) - 2026-11-19
#### Bug Fixes
- run watchdog on a dedicated workqueue - ([ee5b41c](https://github.com/Metirionic/mars-cs-nrf54l/commit/ee5b41c0b5e685cae0226e8c721d9aa36cd3d252)) - Tim Taubert

- - -

## [v1.20.1](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.20.1) - 2026-11-19
#### Bug Fixes
- apply correct pct normalization - ([5387520](https://github.com/Metirionic/mars-cs-nrf54l/commit/53875200a17817a59eec38f828f3a6e993de7cdb)) - Tim Taubert

- - -

## [v1.20.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.20.0) - 2026-11-19
#### Features
- add mode 3 ras handling - ([77bc282](https://github.com/Metirionic/mars-cs-nrf54l/commit/77bc2825d9c601bf2f58417264705a96a41b604b)) - Tim Taubert

- - -

## [v1.19.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.19.0) - 2026-11-17
#### Features
- add mode 1 handling - ([e49e994](https://github.com/Metirionic/mars-cs-nrf54l/commit/e49e994d2dcee394eb5a1cb8a1b92b3810057046)) - Tim Taubert

- - -

## [v1.18.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.18.0) - 2026-11-17
#### Features
- directly send every subevent over uart and enable mode 1 data - ([f90397b](https://github.com/Metirionic/mars-cs-nrf54l/commit/f90397bb228d35d4a256661232af7977880fa1cb)) - Tim Taubert
#### Documentation
- drop the phantom v1.17.1 entry from the changelog - ([eb50397](https://github.com/Metirionic/mars-cs-nrf54l/commit/eb50397f538544effef49bdc573061af5086f317)) - AttilaRoemer

- - -

## [v1.17.2](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.17.2) - 2026-10-31
#### Bug Fixes
- exclude CHANGELOG.md from the NCS version guard scan - ([ec2d097](https://github.com/Metirionic/mars-cs-nrf54l/commit/ec2d097bc4cfee035cade6ae309bde62099fbfee)) - AttilaRoemer

- - -

## [v1.17.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.17.0) - 2026-09-09
#### Features
- (**board**) add KAGA FEI EC4L15BA1-EVB carrier support (A1 presets) - ([5b3d973](https://github.com/Metirionic/mars-cs-nrf54l/commit/5b3d973aaa4b2d0a8a9768205967f3ff3b9d406a)) - AttilaRoemer
#### Documentation
- correct preset-count prose for the KAGA addition - ([c4deb30](https://github.com/Metirionic/mars-cs-nrf54l/commit/c4deb30ac35b0c4209f33cf31ec6c4a5e7547090)) - AttilaRoemer
- fold the KAGA bench findings into the carrier notes - ([9761d29](https://github.com/Metirionic/mars-cs-nrf54l/commit/9761d29aefa04382dfeb27e692c5fa16dbb80cf6)) - AttilaRoemer
- retire the ophelia4ev reflector known-limitation - ([13d0a2a](https://github.com/Metirionic/mars-cs-nrf54l/commit/13d0a2a245434ae1dc64565928202d67bd73e687)) - AttilaRoemer

- - -

## [v1.16.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.16.0) - 2026-09-08
#### Features
- (**board**) add Würth Ophelia-IV MiniEV carrier support (A1 presets) - ([3084db7](https://github.com/Metirionic/mars-cs-nrf54l/commit/3084db7783efb7c75a0a3f96236908092f1dcba7)) - AttilaRoemer
#### Bug Fixes
- (**docs**) GitHub-faithful heading slugs and anchor repairs - ([aa34dc3](https://github.com/Metirionic/mars-cs-nrf54l/commit/aa34dc3e0b7deaf233ca80253484f30121e8ee32)) - AttilaRoemer
#### Documentation
- fold the ophelia4ev bench quirks into the carrier notes - ([b3a7ec0](https://github.com/Metirionic/mars-cs-nrf54l/commit/b3a7ec046416ac5970e0cf7fa9a2c431560dc1bd)) - AttilaRoemer
- pull research snapshots off main — they live on their research branches - ([b785381](https://github.com/Metirionic/mars-cs-nrf54l/commit/b7853813148aa2580e657111f6da69c52df712d0)) - AttilaRoemer

- - -

## [v1.15.1](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.15.1) - 2026-09-03
#### Bug Fixes
- (**cs**) run IPT serialize+UART TX off the BT RX thread (#173) - ([6cec171](https://github.com/Metirionic/mars-cs-nrf54l/commit/6cec1717c1223a61d2bbafec395dbff82a481fed)) - AttilaRoemer
- (**scripts**) assert the console watchdog signature in the #173 capture harness - ([1728977](https://github.com/Metirionic/mars-cs-nrf54l/commit/172897736ab096dd85a3dc34248a606853003950)) - AttilaRoemer
#### Documentation
- re-anchor architecture.md line citations after the #173 fix - ([80ffed2](https://github.com/Metirionic/mars-cs-nrf54l/commit/80ffed24996d2623c8866c2dee56f4487c99c97f)) - AttilaRoemer
#### Refactoring
- (**cs**) hoist shared IPT completion tail; correct #173 comments - ([18486d7](https://github.com/Metirionic/mars-cs-nrf54l/commit/18486d743332a6585576ad24146c62384899b580)) - AttilaRoemer
#### Style
- (**cs**) apply clang-format and EOF newline to the #173 fix - ([b9a7a5b](https://github.com/Metirionic/mars-cs-nrf54l/commit/b9a7a5b1e1fe81b16b1c705aeda41233d89db67a)) - AttilaRoemer

- - -

## [v1.15.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.15.0) - 2026-08-31
#### Features
- (**board**) add Insight SiP ISP2454 carrier support (A1 presets) - ([d6871d2](https://github.com/Metirionic/mars-cs-nrf54l/commit/d6871d23c2ba62431cdcd098cf0c8beed2010546)) - AttilaRoemer
#### Bug Fixes
- (**board**) rephrase LFXO comment so typos stays green - ([98bbbc1](https://github.com/Metirionic/mars-cs-nrf54l/commit/98bbbc1e6457d25efabb1c61c56249dc09aa8cfa)) - AttilaRoemer
#### Documentation
- carry ISP2454 EVK bench quirks into the hardware reference (wayfinder #161) - ([5081e8e](https://github.com/Metirionic/mars-cs-nrf54l/commit/5081e8e717884019c98cb17d37a4365eedcbcf78)) - AttilaRoemer

- - -

## [v1.14.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.14.0) - 2026-08-31
#### Features
- (**board**) add Raytac AN54LV-K15 carrier support (A3 presets) - ([6c59a0a](https://github.com/Metirionic/mars-cs-nrf54l/commit/6c59a0ab3562da1b0393460f710896ed39406c0d)) - AttilaRoemer
#### Bug Fixes
- resolve code-review findings (release counts, stale link, overlay comment) - ([0c346f5](https://github.com/Metirionic/mars-cs-nrf54l/commit/0c346f52188aebc42cab224bb444dc52a3c5b1c5)) - AttilaRoemer
#### Documentation
- (**hardware**) RTT console works for both Raytac roles; document stale-ring clean-read recipe - ([f676d18](https://github.com/Metirionic/mars-cs-nrf54l/commit/f676d182e2f61acdbd078150881fa9817104c7db)) - AttilaRoemer
- (**hardware**) record AN54LV-K15 J1 power path + non-Raytac RTT override - ([45e36a3](https://github.com/Metirionic/mars-cs-nrf54l/commit/45e36a39f1736c9e7077aa91cde001c0df203fa9)) - AttilaRoemer
- (**research**) A3 tone-antenna end-to-end for Raytac-DK pairs (wayfinder #148) - ([122bf1b](https://github.com/Metirionic/mars-cs-nrf54l/commit/122bf1bfb3ff2e62202c487153eaad74ccafa493)) - AttilaRoemer
- (**research**) pin SDC 3-antenna feasibility + SP3T GPIO mapping (wayfinder #147) - ([e623e7b](https://github.com/Metirionic/mars-cs-nrf54l/commit/e623e7b1a840d0609ea37ddb6da14fc6b6dc974c)) - AttilaRoemer
- fix preset enumeration count and unexplained bench shorthand - ([d6143d9](https://github.com/Metirionic/mars-cs-nrf54l/commit/d6143d963455baa80b0f548bdc08d033146704f9)) - AttilaRoemer

- - -

## [v1.13.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.13.0) - 2026-08-27
#### Features
- (**initiator**) support asymmetric pairs — rename a1_1 initiator presets to a1_4 - ([54acb72](https://github.com/Metirionic/mars-cs-nrf54l/commit/54acb72782b7f086c938ae2ef89a77d92e3ed8ab)) - AttilaRoemer
#### Documentation
- (**contributing**) state the CI build jobs' five-preset matrices - ([c8034ae](https://github.com/Metirionic/mars-cs-nrf54l/commit/c8034ae3b6a14a94f3ee8c6665754507d421e826)) - AttilaRoemer
- (**hardware**) document a1_4 initiator presets for asymmetric pairs - ([2074f74](https://github.com/Metirionic/mars-cs-nrf54l/commit/2074f7467a2fb9fc9a60a9d4870413668b59850b)) - AttilaRoemer
- point quickstart and build guides at the a1_4 initiator presets - ([553bd31](https://github.com/Metirionic/mars-cs-nrf54l/commit/553bd316390d8a8a24c50ffa1a7aad6ea0661aea)) - AttilaRoemer

- - -

## [v1.12.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.12.0) - 2026-08-26
#### Features
- (**cs**) size CS timing dynamically from negotiated capabilities - ([b751b3d](https://github.com/Metirionic/mars-cs-nrf54l/commit/b751b3d1f83076828142b2ebaa6c2798d65eec69)) - AttilaRoemer

- - -

## [v1.11.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.11.0) - 2026-08-26
#### Features
- (**ci**) ship nRF54L15 TAG IPT presets in builds and releases - ([2f6a401](https://github.com/Metirionic/mars-cs-nrf54l/commit/2f6a401b0182892eeb9dd3f3e2c2959237364534)) - AttilaRoemer

- - -

## [v1.10.3](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.10.3) - 2026-08-26
#### Bug Fixes
- (**board**) trim nRF54L15 TAG HFXO load cap to 16 pF - ([c767583](https://github.com/Metirionic/mars-cs-nrf54l/commit/c767583b449cceacbf482a3b17479157597acde5)) - AttilaRoemer

- - -

## [v1.10.2](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.10.2) - 2026-08-20
#### Bug Fixes
- (**cs**) use negotiated peer antenna count for CS antenna config (#105) - ([cd2bd97](https://github.com/Metirionic/mars-cs-nrf54l/commit/cd2bd972fc38a8a641fa2d707072f201358bbc56)) - AttilaRoemer

- - -

## [v1.10.1](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.10.1) - 2026-08-20
#### Bug Fixes
- (**initiator**) widen connection interval to 30 ms to stop CS NO_CS_SYNC abort storm - ([058beb1](https://github.com/Metirionic/mars-cs-nrf54l/commit/058beb1ff7b4f0be3ec52866fd54ebd5f28dc7a3)) - AttilaRoemer

- - -

## [v1.10.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.10.0) - 2026-08-19
#### Features
- (**cs**) populate Mode-0 steps in cs_step_parse (RAS + IPT) - ([5d81119](https://github.com/Metirionic/mars-cs-nrf54l/commit/5d8111915fcda69031bc41f4c5a2af1759720481)) - AttilaRoemer
#### Bug Fixes
- (**serialize**) size g_serialized for mars-bluetooth-hci 0.13.2 mode0 growth - ([87c2176](https://github.com/Metirionic/mars-cs-nrf54l/commit/87c2176dae681735775a6e4350ede40604572101)) - AttilaRoemer

- - -

## [v1.9.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.9.0) - 2026-08-14
#### Features
- (**cs**) liveness watchdog — recover from abort-storms (#116) - ([aac72dd](https://github.com/Metirionic/mars-cs-nrf54l/commit/aac72dd2b2e110e4f106d6a8b0036eea02cf639c)) - AttilaRoemer
#### Bug Fixes
- (**cs**) TEST_NO_PET hook arms once on first pet - ([8f174c7](https://github.com/Metirionic/mars-cs-nrf54l/commit/8f174c70201dfd9711f231ed81a83d1fdd67fffe)) - AttilaRoemer
#### Style
- (**cs**) clang-format + cmake-format reflector - ([e070670](https://github.com/Metirionic/mars-cs-nrf54l/commit/e070670a3e52adf10b5697b97669d7cf74c02070)) - AttilaRoemer

- - -

## [v1.9.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.9.0) - 2026-08-14
#### Features
- (**cs**) liveness watchdog — recover from abort-storms - ([afdedaa](https://github.com/Metirionic/mars-cs-nrf54l/commit/afdedaa8d5c57ef5e436e3d778a8c9b8adb46e89)) - AttilaRoemer

- - -

## [v1.8.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.8.0) - 2026-08-13
#### Features
- add rf pwr config - ([8fbc71f](https://github.com/Metirionic/mars-cs-nrf54l/commit/8fbc71f08c5bc61ed38642353ee4fe927e6ada03)) - Yan Wu
#### Bug Fixes
- (**initiator**) recover the data path on RAS on-demand RD errors - ([510c937](https://github.com/Metirionic/mars-cs-nrf54l/commit/510c9379adea9d1c41040d54fdc5ee911787acd0)) - AttilaRoemer
#### Style
- clang-format include block in initiator main.c - ([fb67f25](https://github.com/Metirionic/mars-cs-nrf54l/commit/fb67f25564605913c1e14c902ead38fd18a13b46)) - AttilaRoemer

- - -

## [v1.8.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.8.0) - 2026-08-13
#### Features
- add rf pwr config - ([d2d19d2](https://github.com/Metirionic/mars-cs-nrf54l/commit/d2d19d2017ae04583d0cde84c838385c3374d7ee)) - Yan Wu
#### Bug Fixes
- (**initiator**) recover the data path on RAS on-demand RD errors - ([1a9b906](https://github.com/Metirionic/mars-cs-nrf54l/commit/1a9b906fb5db5b3971e15aad909949e82703de3c)) - AttilaRoemer

- - -

## [v1.7.1](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.7.1) - 2026-07-22
#### Bug Fixes
- (**serialize**) size g_serialized for mars-bluetooth-hci 0.12.0 mode1 growth - ([c7c69fb](https://github.com/Metirionic/mars-cs-nrf54l/commit/c7c69fb347cab38997b61a806da43213f2beefac)) - AttilaRoemer

- - -

## [v1.7.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.7.0) - 2026-07-21
#### Features
- (**cs**) single subevent and MAIN_MODE_2_NO_SUB_MODE for RAS - ([b3a64a3](https://github.com/Metirionic/mars-cs-nrf54l/commit/b3a64a3b308dd9e869e5e1cd3ab2a44e197e92ef)) - AttilaRoemer
#### Style
- clang-format config_params initializer - ([d4f3316](https://github.com/Metirionic/mars-cs-nrf54l/commit/d4f3316f3c26558019575f3a26f36b31bac7afd8)) - AttilaRoemer

- - -

## [v1.6.3](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.6.3) - 2026-07-14
#### Bug Fixes
- Ezurio pin assignments - ([3d76a74](https://github.com/Metirionic/mars-cs-nrf54l/commit/3d76a747caed0427be38f4bab74c23a73e397955)) - Adrian Figueroa
#### Documentation
- (**architecture**) fix IPT mermaid render and Kconfig cell - ([263d270](https://github.com/Metirionic/mars-cs-nrf54l/commit/263d2704e57b22cb538acc2abe53a0cb51749a68)) - AttilaRoemer, Claude
- (**architecture**) document IPT data flow and RAS-vs-IPT contrast - ([b48f136](https://github.com/Metirionic/mars-cs-nrf54l/commit/b48f1363c172b351950b82caba6ceb63b760f6f2)) - AttilaRoemer, Claude
- (**build-from-source**) present RAS/IPT peer build pairs; mirror release.yml CI preset list - ([c6d0799](https://github.com/Metirionic/mars-cs-nrf54l/commit/c6d07999a5bf0600cfd63beee261eddd2ead06f0)) - AttilaRoemer, Claude
- (**flash-quickstart**) add IPT pairing with equal billing and fix stale .hex count - ([6c2d0d1](https://github.com/Metirionic/mars-cs-nrf54l/commit/6c2d0d1b13aae061a82995b4ca1ccb7b7df76a96)) - AttilaRoemer, Claude
- (**hardware**) make tone-antenna section role-aware and complete - ([8391a81](https://github.com/Metirionic/mars-cs-nrf54l/commit/8391a813a72d3741ad19d32d84350526d4246f93)) - AttilaRoemer, Claude
- (**hardware**) fill missing DK RAS presets; drop false Unreferenced-fragments bullet - ([e833897](https://github.com/Metirionic/mars-cs-nrf54l/commit/e833897e0a2076ca264bfce23df05269b5aaeba7)) - AttilaRoemer, Claude
- (**hardware**) add IPT presets and inline_pct fragments to the preset table - ([c23dcc8](https://github.com/Metirionic/mars-cs-nrf54l/commit/c23dcc8bfe0e88974693c1df92ad00f604b5149c)) - AttilaRoemer, Claude
- (**readme**) present RAS and IPT as peer choices with recommended pairs - ([b72154e](https://github.com/Metirionic/mars-cs-nrf54l/commit/b72154e5d07ba4f9f002b11c1ac4c299a4b880d9)) - AttilaRoemer, Claude

- - -

## [v1.6.2](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.6.2) - 2026-07-10
#### Bug Fixes
- (**ci**) correct zephyr.hex fallback path in build.sh - ([a4fa796](https://github.com/Metirionic/mars-cs-nrf54l/commit/a4fa7960175df0b5210304f88c31f13fe05feaef)) - AttilaRoemer, Claude
- (**ci**) remove 'local' keyword outside function in build.sh - ([8f0f8ed](https://github.com/Metirionic/mars-cs-nrf54l/commit/8f0f8ed7fa6a6adf3a2a21d38f86b8a86f4be456)) - AttilaRoemer, Claude
#### Style
- apply cmake-format to common/CMakeLists.txt - ([869f572](https://github.com/Metirionic/mars-cs-nrf54l/commit/869f572d3e71cefa8d912a26a262d015c55707bb)) - AttilaRoemer, Claude

- - -

## [v1.6.1](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.6.1) - 2026-07-10
#### Bug Fixes
- (**initiator**) unshadow latest_local_steps in IPT procedure-complete block - ([f403ff7](https://github.com/Metirionic/mars-cs-nrf54l/commit/f403ff755ca2557f0cb1d5d9e4ef99726fb1bc99)) - Adrian Figueroa

- - -

## [v1.6.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.6.0) - 2026-07-10
#### Features
- share subevent populate + generalize IPT inline-result skeleton - ([201820d](https://github.com/Metirionic/mars-cs-nrf54l/commit/201820d34b25f423c1b5d9cdef77929c745df610)) - Adrian Figueroa, Claude
#### Style
- formatting - ([0fe36ee](https://github.com/Metirionic/mars-cs-nrf54l/commit/0fe36eec737d214ec40ebbd0a1ef218bcb075a3c)) - Adrian Figueroa

- - -

## [v1.5.1](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.5.1) - 2026-07-09
#### Bug Fixes
- (**reflector**) return on CS default settings failure - ([9820ca2](https://github.com/Metirionic/mars-cs-nrf54l/commit/9820ca24ca53c5867529e94b2b2c7a78244029df)) - AttilaRoemer

- - -

## [v1.5.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.5.0) - 2026-07-09
#### Features
- (**board**) add Minewsemi ME54BE01 (ME54BS01-nRF54L15) support - ([1d0e797](https://github.com/Metirionic/mars-cs-nrf54l/commit/1d0e797ce9d9b3eb89b95932f46d49837e4121c2)) - AttilaRoemer, Claude

- - -

## [v1.4.1](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.4.1) - 2026-07-08
#### Bug Fixes
- reflector antenna count - ([92ef0e2](https://github.com/Metirionic/mars-cs-nrf54l/commit/92ef0e26dba88266bea919c8527e7c87fd8a8b59)) - Adrian Figueroa
- consider antenna permutation index - ([2dc40d2](https://github.com/Metirionic/mars-cs-nrf54l/commit/2dc40d25b42094400d68d95711bf448ab062ccb0)) - Adrian Figueroa

- - -

## [v1.4.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.4.0) - 2026-07-07
#### Features
- Inline PCT support (v3.1.1) - ([6b7129c](https://github.com/Metirionic/mars-cs-nrf54l/commit/6b7129cca75885332616b40f5c06742b390852ee)) - Adrian Figueroa
#### Bug Fixes
- (**initiator**) return sem_local_steps token on IPT buffer-overflow path - ([d14340f](https://github.com/Metirionic/mars-cs-nrf54l/commit/d14340fa03eafa806e96041102fea68d4aeabb06)) - AttilaRoemer, Claude
- (**initiator**) gate async UART TX on completion to fix g_serialized reuse race - ([4302591](https://github.com/Metirionic/mars-cs-nrf54l/commit/4302591e127005bb059d0397523f73fb7d42a0fb)) - AttilaRoemer, Claude
- (**ipt**) derive MAX_TONE_COUNT from MARS_CS_IPT_MAX_ANTENNA_PATHS + 1 - ([769caf7](https://github.com/Metirionic/mars-cs-nrf54l/commit/769caf756fccf8d617dba762b719c7f8790aed41)) - AttilaRoemer, Claude
- (**ipt**) share MARS_CS_IPT_STEP_FRAMING_LEN with cs_step_parse walk loop - ([4d24e60](https://github.com/Metirionic/mars-cs-nrf54l/commit/4d24e60e5d22eed3ae8d3b95948b618f2b128207)) - AttilaRoemer, Claude
- (**ipt**) share CONFIG_BT_DEVICE_NAME so scan filter can't drift from ad name - ([54f0cc0](https://github.com/Metirionic/mars-cs-nrf54l/commit/54f0cc0a4dbad209b36d5d054fb9c3be5b6831b7)) - AttilaRoemer, Claude
- (**kconfig**) factor MARS_CS_INLINE_PCT menu into common/Kconfig - ([7f79e3d](https://github.com/Metirionic/mars-cs-nrf54l/commit/7f79e3d103ce4619b4e51e730e07acb170f73703)) - AttilaRoemer, Claude
- (**tag**) fix Fanstel uart20 sleep-state pin leak + review cleanups - ([dff37dd](https://github.com/Metirionic/mars-cs-nrf54l/commit/dff37ddea3de85e2074a3fb1cdfadb4a06630eec)) - AttilaRoemer, Claude
- (**tag**) use single UART (uart20) + RTT console for tag presets - ([1352d7b](https://github.com/Metirionic/mars-cs-nrf54l/commit/1352d7ba9fa9044bf1fe6237efb2a2af62d45cac)) - AttilaRoemer, Claude
- (**tag**) use nrf54l15tag base board for tag presets - ([5f70f9e](https://github.com/Metirionic/mars-cs-nrf54l/commit/5f70f9e8eb812f3e6f5cf96b883d601fc2a3cad0)) - AttilaRoemer, Claude
- tag setup - ([335109a](https://github.com/Metirionic/mars-cs-nrf54l/commit/335109a8d7b830258df2a93889db5af4ad1231f0)) - Adrian Figueroa
- board naming - ([ae89c39](https://github.com/Metirionic/mars-cs-nrf54l/commit/ae89c39e2aab62649d60ebdec70647b6c69ebea4)) - Adrian Figueroa
- build presets - ([cc49324](https://github.com/Metirionic/mars-cs-nrf54l/commit/cc49324b65c51fdad5c2d17b159a574a50e65c82)) - Adrian Figueroa
- use older NCS version (3.3.0) - ([c869264](https://github.com/Metirionic/mars-cs-nrf54l/commit/c8692643c60ccc10dbc919df6467290463d8693e)) - Adrian Figueroa
- slow down measurement speed for binary transfer - ([3cddd56](https://github.com/Metirionic/mars-cs-nrf54l/commit/3cddd56a6dcfdecdee381b969da58b28809f859e)) - Adrian Figueroa
- shorten connection interval - ([a092cc2](https://github.com/Metirionic/mars-cs-nrf54l/commit/a092cc2976b63683bf8cb810516557da181020ad)) - Adrian Figueroa
- variable names - ([2ffc439](https://github.com/Metirionic/mars-cs-nrf54l/commit/2ffc4395d0c4384d51201fd78b244ab093625ecc)) - Adrian Figueroa
- variable naming - ([56e0a99](https://github.com/Metirionic/mars-cs-nrf54l/commit/56e0a9925fa6e81b7a1474fa8a16fcb4381d9eb0)) - Adrian Figueroa
- formatting - ([562d219](https://github.com/Metirionic/mars-cs-nrf54l/commit/562d219d8bad8871158337ca3f0c47f699215b5a)) - Adrian Figueroa
#### Documentation
- (**cs**) record all-builds procedure-cadence decision (#41) - ([9011351](https://github.com/Metirionic/mars-cs-nrf54l/commit/901135189f62de776fe285eb845cfd180c12caa5)) - AttilaRoemer, Claude
- (**tag**) note nrf54l15tag.conf in EXTRA_CONF_FILE + Kconfig-fragment framing - ([ad126a4](https://github.com/Metirionic/mars-cs-nrf54l/commit/ad126a4298813ded2d8a41e4d756c16776bbbdca)) - AttilaRoemer, Claude
- (**tag**) finish TAG exceptions for chosen-node blankets + CI label - ([02f9438](https://github.com/Metirionic/mars-cs-nrf54l/commit/02f9438e8f0d1c39a0d2102c023c1a0cbaa00a09)) - AttilaRoemer, Claude
- (**tag**) fix RTT console claim, displayName rule, and architecture.md BOARD - ([e2c1ed4](https://github.com/Metirionic/mars-cs-nrf54l/commit/e2c1ed4c01c1bebbf2c3f5eecdfa97f7ade24743)) - AttilaRoemer, Claude
- (**tag**) fix stale CONFIG_SERIAL refs + multiplexing-mode blanket - ([0d4130b](https://github.com/Metirionic/mars-cs-nrf54l/commit/0d4130b1444789890a372aa560ddc552f64a4161)) - AttilaRoemer, Claude
- (**tag**) document nRF54L15 TAG UART wiring + FT232R requirement - ([e07ad9d](https://github.com/Metirionic/mars-cs-nrf54l/commit/e07ad9deaa07bd1835693cfcef642b847bfc2daf)) - AttilaRoemer, Claude
#### Refactoring
- (**tag**) drop redundant reflector CONFIG_SERIAL + 4-space overlays - ([4362db0](https://github.com/Metirionic/mars-cs-nrf54l/commit/4362db0027461a40f3fcffa33de8640027cde82f)) - AttilaRoemer, Claude
- (**tag**) address PR #50 review findings - ([0b06c4a](https://github.com/Metirionic/mars-cs-nrf54l/commit/0b06c4a7bc2cf4587d83e9ec8e166afb0f9655dc)) - AttilaRoemer, Claude
- deduplicate RAS/IPT code paths - ([b2845eb](https://github.com/Metirionic/mars-cs-nrf54l/commit/b2845ebbc04529bb9c51758eabf606d45543767b)) - Adrian Figueroa
#### Style
- apply clang-format + end-of-file-fixer to IPT files - ([8d40ecf](https://github.com/Metirionic/mars-cs-nrf54l/commit/8d40ecf4eab56eebfc660e4259279a637b5b380d)) - AttilaRoemer, Claude
- formatting - ([f14c58e](https://github.com/Metirionic/mars-cs-nrf54l/commit/f14c58e102e84f6073df17c9df25197dd994cc26)) - Adrian Figueroa
- adjust coding style - ([790757b](https://github.com/Metirionic/mars-cs-nrf54l/commit/790757b0b93a52a24e17df87c88e799abfe20142)) - Adrian Figueroa

- - -

## [v1.3.7](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.3.7) - 2026-07-06
#### Bug Fixes
- add review comment - ([f358438](https://github.com/Metirionic/mars-cs-nrf54l/commit/f358438358f5dd74b88f54f7134e0611385d9e31)) - Yan Wu

- - -

## [v1.3.6](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.3.6) - 2026-07-04
#### Bug Fixes
- hint 'west update' for partial workspaces; restore empty-ws_root guard - ([a775afc](https://github.com/Metirionic/mars-cs-nrf54l/commit/a775afca81673ac0ecb587009d0fa6d87dfd6fb3)) - AttilaRoemer, Claude
- validate NCS workspace and surface broken-west errors in find_ncs_dir - ([626a2da](https://github.com/Metirionic/mars-cs-nrf54l/commit/626a2da5e413e64acf28aa47751d29607c87b80b)) - AttilaRoemer, Claude
- add west topdir fallback to find_ncs_dir; drop NCS_DIR workaround - ([936c13a](https://github.com/Metirionic/mars-cs-nrf54l/commit/936c13adec1ddea949e490abcc459f78c13f73ec)) - AttilaRoemer, Claude

- - -

## [v1.3.5](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.3.5) - 2026-07-02
#### Bug Fixes
- detect existing release by HTTP status, not gh stderr prose - ([6579644](https://github.com/Metirionic/mars-cs-nrf54l/commit/6579644940265b62883285008d9ac586d3c9ad82)) - AttilaRoemer, Claude
- make release step idempotent so re-runs can't duplicate notes - ([00e8c37](https://github.com/Metirionic/mars-cs-nrf54l/commit/00e8c378b43f67510e6b97e0f76686e1fa3245c5)) - AttilaRoemer, Claude

- - -

## [v1.3.4](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.3.4) - 2026-07-01
#### Bug Fixes
- gate bump detection on semver tag shape, not cog prose - ([5a20402](https://github.com/Metirionic/mars-cs-nrf54l/commit/5a20402b9093cbdbc2d0df67ded1b4fa1fc88bf0)) - AttilaRoemer, Claude
- detect no-bump from cog dry-run output, not exit code - ([d48d2ff](https://github.com/Metirionic/mars-cs-nrf54l/commit/d48d2ffa20954185d01a26702aa350991532edca)) - AttilaRoemer, Claude
#### Documentation
- point west flash at the preset build dir in build-from-source - ([8f1e23d](https://github.com/Metirionic/mars-cs-nrf54l/commit/8f1e23d22e18cff8ea160bb7fbd0c26a81eb3834)) - AttilaRoemer, Claude
- scope flash-quickstart out-of-scope bullet to prebuilt flashing - ([547ccdb](https://github.com/Metirionic/mars-cs-nrf54l/commit/547ccdb63ff0b52b3fc180e7bdff15677477447c)) - AttilaRoemer, Claude
- rework README into landing page with flash/build entry links - ([cc7ee36](https://github.com/Metirionic/mars-cs-nrf54l/commit/cc7ee36f84b245a1ff87cd949e0c125485e2f782)) - AttilaRoemer, Claude
- add build-from-source guide - ([e05ce5d](https://github.com/Metirionic/mars-cs-nrf54l/commit/e05ce5d1276ac6a445c4a4d6557d6dc685bbe94f)) - AttilaRoemer, Claude

- - -

## [v1.3.3](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.3.3) - 2026-07-01
#### Bug Fixes
- use custom cocogitto changelog template to avoid duplicated commit SHAs in version headers - ([651e09d](https://github.com/Metirionic/mars-cs-nrf54l/commit/651e09d6b07441675c5db06ee66dde2b13b9ed8b)) - test, Claude

- - -

## [v1.3.2](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.3.2) - 2026-07-01
#### Bug Fixes
- resolve measurement issue on initiator with combination of 1 antenna and 4 paths - ([df43fed](https://github.com/Metirionic/mars-cs-nrf54l/commit/df43fed03a8801c722a71b34e551b32fd72aefe3)) - Yan Wu
#### Documentation
- correct cog bump --auto enforcement claim in contributing guide - ([27ac3c5](https://github.com/Metirionic/mars-cs-nrf54l/commit/27ac3c503d01d514aa5415cf559655c044309804)) - AttilaRoemer, Claude
- add contributing guide for commit and lint tooling - ([fefe368](https://github.com/Metirionic/mars-cs-nrf54l/commit/fefe36879d1f225f8081031547a9e45d99864539)) - AttilaRoemer, Claude
#### Refactoring
- add review comment - ([148968c](https://github.com/Metirionic/mars-cs-nrf54l/commit/148968c33b17f5cff2ab9b5eac1ab26ef853e23b)) - Yan Wu
- add review comment - ([c6ed608](https://github.com/Metirionic/mars-cs-nrf54l/commit/c6ed608d76020be57f31aef97495e9135ffc5abb)) - Yan Wu
- fix lint issues - ([74dd304](https://github.com/Metirionic/mars-cs-nrf54l/commit/74dd304a74b9e4367d5ea7d09255a1d88335f05c)) - Yan Wu

- - -

## [v1.3.1](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.3.1) - 2026-06-30
#### Bug Fixes
- add trailing newline to architecture.md - ([ef22678](https://github.com/Metirionic/mars-cs-nrf54l/commit/ef226788540af45b1407fd725ed2d3001edd1f70)) - AttilaRoemer, Claude
#### Documentation
- add architecture overview for the firmware - ([bfc2c3b](https://github.com/Metirionic/mars-cs-nrf54l/commit/bfc2c3bb1fc7f35bd888a486aeff94e33ff1d33e)) - AttilaRoemer, Claude
- fix hardware-reference claims and make it the preset-table source - ([2503dd3](https://github.com/Metirionic/mars-cs-nrf54l/commit/2503dd36071f5a7cfd190e5c5b2604a125f2c8a6)) - AttilaRoemer, Claude
- add hardware reference for boards, UARTs, and antenna/path presets - ([c04a208](https://github.com/Metirionic/mars-cs-nrf54l/commit/c04a20866f35506ea1f4b5c83f9beb4aea941378)) - AttilaRoemer, Claude
- dedupe CS-procedure-running note in flash-quickstart - ([1f03061](https://github.com/Metirionic/mars-cs-nrf54l/commit/1f03061383cb151a5fc19df4763e9a0463628d69)) - AttilaRoemer, Claude
- add flash-quickstart guide for prebuilt-firmware evaluators - ([45863ab](https://github.com/Metirionic/mars-cs-nrf54l/commit/45863abee389a2fbfb18b4745b7ddae94ee25e61)) - AttilaRoemer, Claude

- - -

## [v1.3.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.3.0) - 2026-06-30
#### Features
- add install codifier + onboarding-verification CI - ([2e11133](https://github.com/Metirionic/mars-cs-nrf54l/commit/2e1113333b93866dd713c0fa62453cdb344cfed3)) - AttilaRoemer, Claude

- - -

## [v1.2.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.2.0) - 2026-06-16
#### Features
- use latest mars-common - ([2a6264e](https://github.com/Metirionic/mars-cs-nrf54l/commit/2a6264eadff58389d61d867a25a944a0eacdebc4)) - Adrian Figueroa

- - -

## [v1.1.0](https://github.com/Metirionic/mars-cs-nrf54l/releases/tag/v1.1.0) - 2026-06-12
#### Features
- add automated release notes with changelog and build info - ([bf4386b](https://github.com/Metirionic/mars-cs-nrf54l/commit/bf4386bf0ffd99f4231ddc49a124a37bcafbe55d)) - Adrian Figueroa
#### Bug Fixes
- formatting - ([65439a2](https://github.com/Metirionic/mars-cs-nrf54l/commit/65439a21df0aeafe2234592647c3557486346f95)) - Adrian Figueroa
- remove monorepo mode from cog.toml and use v-prefixed tags - ([f1ed9b1](https://github.com/Metirionic/mars-cs-nrf54l/commit/f1ed9b11c3ba453dbc053ecc568994c59921e6c6)) - Adrian Figueroa
- logging info - ([b00145f](https://github.com/Metirionic/mars-cs-nrf54l/commit/b00145fba1b121b96cb13daf9d07d7347f816446)) - Adrian Figueroa

- - -


Changelog generated by [cocogitto](https://github.com/cocogitto/cocogitto).