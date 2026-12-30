# SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
# Required Notice: Copyright (c) 2026 The One Handed On Demand authors
# Builds ..\OneHandedOnDemand.asi. Needs Visual Studio 2022 or 2026 with the C++ workload.
#   powershell -ExecutionPolicy Bypass -File src\build.ps1
$ErrorActionPreference = 'Stop'
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vs) { throw 'Visual Studio with the "Desktop development with C++" workload was not found.' }
$obj = Join-Path ([IO.Path]::GetTempPath()) "OneHandedOnDemand-$PID"
New-Item -ItemType Directory -Force $obj | Out-Null
try {
    cmd /c "`"$vs\VC\Auxiliary\Build\vcvars64.bat`" >nul 2>nul && cd /d `"$PSScriptRoot`" && cl /nologo /std:c++20 /EHsc /O2 /MT /W3 /utf-8 /LD /Fo`"$obj\\`" OneHandedOnDemand.cpp /link /OUT:`"..\OneHandedOnDemand.asi`" /IMPLIB:`"$obj\x.lib`" sdk\ViceHook.lib user32.lib"
    if ($LASTEXITCODE) { throw 'It did not build.' }
} finally { Remove-Item $obj -Recurse -Force }
