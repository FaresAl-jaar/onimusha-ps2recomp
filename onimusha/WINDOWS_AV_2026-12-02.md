# Windows gameplay test, 2 December 2026

The installed Onimusha.exe has SHA-256 `06695781fd9fc436b83065d897eef7f4ebebe96453ab3b521b6c2c71e5bba333`. It matches the executable inside [Actions run 43](https://github.com/FaresAl-jaar/onimusha-ps2recomp/actions/runs/46270801100) at `59843c3`. The source baseline for this test branch is PR 4 at `c45cce5`.

Memory card 1, file 1 shows **Stage 2 Cleared**, Normal, play time 0:12:17, two saves. Loading it plays a conversation between Soki and his companion in a wooden room, then gives the player control there. Tests used a copied memory card, GPU 3×, 3840 × 2160 fullscreen, and the DoD2.5 HD pack (2,474 replacements indexed).

## Audio and frame timing

| Sample | Observation |
| --- | --- |
| Two slow intervals in the original gameplay log | Both averaged 18.2 VBlanks/s. Per second, the game thread waited 510 and 511 ms for VIF1 at presentation. The worker spent 592 ms/s in VU1 in both intervals. The audio callback counted 45 and 46 dry events per ten-second interval. |
| Installed executable, slot 1 conversation under concurrent compiler load | ADXT reached PLAY. In 12 s of Scarlett WASAPI loopback capture the SPU2 produced 3.81 s of stereo PCM at 48 kHz. In 10-ms blocks, 0% of the SPU2 blocks and 67.6% of the Windows blocks had a peak below 8 counts on the signed 16-bit scale. |
| Locally built PR 4, slot 1 conversation, compiler idle | The same capture method found 12.09 s of SPU2 PCM in 12 s of wall time. Neither recording had a 10-ms block below that threshold. |
| PR 4, standing in the room after the conversation | At approximately 60 VBlanks/s the callback repeatedly discarded excess queued audio, typically twice per ten-second interval. |

During the slow capture the emulator delivered too few samples to sustain real-time playback. The host callback inserts silence when the shared SPU2 stream runs dry and waits for 2,400 frames to re-prime. Speech, music and effects carried on that stream share these gaps. Host-decoded movie audio is mixed afterwards. The captures do not establish which individual ADX streams contained music or speech. The difference in compiler load precludes using the two recordings as a speedup benchmark.

## Graphics and controls

The installed build displayed a green-white wash over nearly the entire room. Soki and the room were barely visible in a 3840 × 2160 capture of the game window. The bright overlay is present in the captured image. This observation is distinct from the reported black rectangles around white effects at the red-armored boss.

The title menu, memory-card selection, file selection and load confirmation responded to keyboard input. The outstanding scene tests are the boss effect at GPU 3× with and without HD, followed if needed by GPU and CPU at 1× without HD, and camera collision while targeting near walls. Physical controller input and a full movie with sound still need a regression pass.
