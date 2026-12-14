$ErrorActionPreference = "Stop"

$UE = "S:\EpicGamesLibrary\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe"
$Proj = "S:\Dev\Unreal-Scripting-Work\01-Tactical-Stealth\TacticalStealth.uproject"
$Map = "/Game/Maps/L_StealthShowcase"
$OutDir = "S:\Dev\Unreal-Scripting-Work\01-Tactical-Stealth\Showcase"
$CaptureDir = "S:\Dev\Unreal-Scripting-Work\01-Tactical-Stealth\Saved\Screenshots\WindowsEditor"
New-Item -ItemType Directory -Force -Path $OutDir | Out-Null

$Clips = @(
    @{ Name = "TacticalStealth_MainShowcase"; Duration = 25; PosterAt = 12.0 },
    @{ Name = "Clip01_LightExposure";         Duration = 7;  PosterAt = 3.5  },
    @{ Name = "Clip02_LightSwitch";           Duration = 6;  PosterAt = 2.0  },
    @{ Name = "Clip03_NoiseStance";           Duration = 8;  PosterAt = 2.5  },
    @{ Name = "Clip04_GuardInvestigation";    Duration = 8;  PosterAt = 4.5  },
    @{ Name = "Clip05_CaughtAndReset";        Duration = 7;  PosterAt = 3.0  }
)

foreach ($c in $Clips) {
    $name = $c.Name
    $posterAt = $c.PosterAt
    $mp4 = Join-Path $OutDir "$name.mp4"
    $webp = Join-Path $OutDir "$name-poster.webp"

    if (Test-Path $CaptureDir) {
        Remove-Item (Join-Path $CaptureDir "MovieFrame*.png") -Force -ErrorAction SilentlyContinue
    }

    Write-Output "=== Capturing $name via -DUMPMOVIE (30 fps, 1280x720) ==="
    Start-Process -FilePath $UE -ArgumentList @(
        $Proj, $Map, "-game",
        "-ResX=1280", "-ResY=720", "-Windowed", "-ForceRes",
        "-NoSplash", "-NoSound", "-Unattended",
        "-DUMPMOVIE", "-BENCHMARK", "-FPS=30",
        "-StealthDemo=$name"
    ) -PassThru -Wait | Out-Null

    $frames = Get-ChildItem -Path $CaptureDir -Filter "MovieFrame*.png" -ErrorAction SilentlyContinue
    if (-not $frames -or $frames.Count -lt 10) {
        throw "No MovieFrame PNGs captured for $name"
    }

    Write-Output "Captured $($frames.Count) frames for $name. Encoding MP4..."
    & ffmpeg -y -hide_banner -loglevel warning `
        -framerate 30 -i (Join-Path $CaptureDir "MovieFrame%05d.png") `
        -f lavfi -i "anullsrc=channel_layout=stereo:sample_rate=44100" `
        -vf "scale=1280:720:force_original_aspect_ratio=decrease,pad=1280:720:(ow-iw)/2:(oh-ih)/2" `
        -c:v libx264 -preset fast -crf 23 -pix_fmt yuv420p -r 30 `
        -c:a aac -b:a 64k -shortest `
        -movflags +faststart `
        $mp4

    # Export poster .webp
    & ffmpeg -y -hide_banner -loglevel warning `
        -ss $posterAt -i $mp4 -vframes 1 -c:v libwebp -quality 85 $webp

    # Cleanup temp frames
    Remove-Item (Join-Path $CaptureDir "MovieFrame*.png") -Force -ErrorAction SilentlyContinue
    Write-Output "Saved: $mp4 and $webp"
}

Write-Output "=== ALL RECORDINGS COMPLETE ==="
