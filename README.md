# Unreal Scripting Work

Modular **Unreal Engine 5.8 (C++)** gameplay systems and vertical slices built for [danipp.tech](https://danipp.tech).

## Projects

### `01-Tactical-Stealth` — Tactical Stealth & Systemic AI Vertical Slice

A compact, C++-driven stealth vertical slice built in **Unreal Engine 5.8.4** featuring dynamic Lumen lighting, real-time light exposure, acoustic footstep propagation, AI Perception (sight + hearing), graduated suspicion, and an always-on showcase debug overlay.

#### Core Systems (`01-Tactical-Stealth/Source/TacticalStealth/`)
- **Light & Shadow Visibility (`UStealthVisibilitySubsystem`)**: Real-time `[0..1]` exposure calculation using occlusion traces against active `SpotLight`, `PointLight`, and `DirectionalLight` sources with distance/cone attenuation and crouch scaling.
- **Acoustic Noise Propagation (`AStealthCharacter`)**: Stance-scaled footstep noise events (`Crouch` / `Walk` / `Sprint`) routed into `UAISense_Hearing` with expanding world-space debug noise rings.
- **Graduated Suspicion & Guard AI (`AStealthAIController` + `AStealthGuardCharacter`)**: `UAIPerceptionComponent` (sight + hearing) driving `Unaware → Suspicious → Investigating → Alerted`, waypoint patrol, last-known-position investigation, checkpoint reset on full detection, and color-coded vision cones.
- **Interactive Lighting (`AStealthLightSwitch`)**: Press `E` near the wall switch to toggle overhead Lumen spotlights and dynamically alter stealth visibility.
- **Scripted Demo Mode (`UStealthDemoComponent`)**: Deterministic `-StealthDemo=<ClipName>` playback used to capture automated standalone recordings while the guard runs its live AI.
- **Automated Verification (`StealthAutomationTests.cpp`)**: Passing Unreal Automation Tests (`2/2`) covering visibility attenuation/crouch scaling and suspicion state thresholds.

#### Showcase Recordings
See [`01-Tactical-Stealth/Showcase/README.md`](01-Tactical-Stealth/Showcase/README.md) for all 6 automated standalone clips (`1280x720`, `30 fps`, H.264 + AAC + `faststart`) and `.webp` poster frames.
