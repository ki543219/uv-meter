# Converts web/index.html into uv_meter/page.h (embedded web page for the XIAO).
# Usage (from the project folder):
#   powershell -ExecutionPolicy Bypass -File tools\build_page.ps1
# Kept ASCII-only on purpose: Windows PowerShell 5.1 misreads UTF-8 scripts without a BOM.
$root = Split-Path $PSScriptRoot -Parent
$src  = Join-Path $root 'web\index.html'
$dst  = Join-Path $root 'uv_meter\page.h'

$utf8 = New-Object Text.UTF8Encoding($false)
$html = [IO.File]::ReadAllText($src, $utf8)
if ($html.Contains(')rawliteral')) { throw "index.html must not contain the text ')rawliteral'." }

$nl = "`n"
$out = '// =============================================================' + $nl +
       '//  page.h - web page shown on the phone (GENERATED FILE - do not edit)' + $nl +
       '//  Source: web/index.html  ->  regenerate with tools/build_page.ps1' + $nl +
       '// =============================================================' + $nl +
       '#pragma once' + $nl + $nl +
       'const char PAGE[] PROGMEM = R"rawliteral(' + $nl +
       $html + $nl +
       ')rawliteral";' + $nl

[IO.File]::WriteAllText($dst, $out, $utf8)
"page.h written: {0:N0} bytes" -f (Get-Item $dst).Length
