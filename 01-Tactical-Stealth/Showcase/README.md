# Tactical Stealth Showcase Recordings (Unreal Engine 5.8)

Automated, deterministic gameplay recordings captured directly from Standalone (`-game -DUMPMOVIE -BENCHMARK -FPS=30`) runs of `/Game/Maps/L_StealthShowcase` driven by `UStealthDemoComponent` (`-StealthDemo=<ClipName>`).

- **Format:** MP4 (H.264 `yuv420p`, `1280x720`, `30 fps`, AAC audio track, `faststart`)
- **Posters:** WebP (`<Name>-poster.webp`)

| File | Duration | Size | Caption (EN) | Caption (ES) |
|---|---|---|---|---|
| `TacticalStealth_MainShowcase.mp4` | 25.10 s | 2.99 MB | Full vertical slice: shadow-to-light exposure, light switch toggle, sprint vs. crouch noise rings, guard investigation, and detection reset. | Vertical slice completo: exposición de sombra a luz, interruptor de luces, anillos de ruido al correr vs. agacharse, investigación del guardia y reinicio al ser detectado. |
| `Clip01_LightExposure.mp4` | 7.10 s | 0.81 MB | Moving from the dark entry alcove toward the lit corridor with real-time light exposure HUD and noise rings. | Desplazamiento desde el nicho oscuro hacia el pasillo iluminado con HUD de exposición lumínica y anillos de ruido en tiempo real. |
| `Clip02_LightSwitch.mp4` | 6.10 s | 0.29 MB | Approaching the wall switch (`[E] TURN OFF OVERHEAD LIGHTS`) and toggling off the overhead Lumen spotlights. | Acercamiento al interruptor de pared (`[E] TURN OFF OVERHEAD LIGHTS`) y apagado de las luces cenitales Lumen. |
| `Clip03_NoiseStance.mp4` | 8.10 s | 1.13 MB | Sprinting vs. crouching along the corridor, triggering acoustic noise rings and driving guard suspicion up to `INVESTIGATING`. | Correr frente a agacharse en el pasillo, generando anillos de ruido acústico que elevan la sospecha del guardia a `INVESTIGATING`. |
| `Clip04_GuardInvestigation.mp4` | 8.10 s | 0.79 MB | Guard hears sprint footsteps, shifts to `SUSPICIOUS` / `INVESTIGATING`, and moves toward the last known noise position. | El guardia escucha pasos corriendo, pasa a `SUSPICIOUS` / `INVESTIGATING` y se desplaza hacia la última posición conocida del ruido. |
| `Clip05_CaughtAndReset.mp4` | 7.10 s | 0.21 MB | Stepping into the guard's sight cone to demonstrate suspicion buildup and checkpoint reset behavior. | Entrada en el cono de visión del guardia para demostrar la acumulación de sospecha y el reinicio de punto de control. |

### Poster Frames
- `TacticalStealth_MainShowcase-poster.webp` (13.1 KB)
- `Clip01_LightExposure-poster.webp` (23.3 KB)
- `Clip02_LightSwitch-poster.webp` (24.8 KB)
- `Clip03_NoiseStance-poster.webp` (20.8 KB)
- `Clip04_GuardInvestigation-poster.webp` (29.2 KB)
- `Clip05_CaughtAndReset-poster.webp` (22.6 KB)
