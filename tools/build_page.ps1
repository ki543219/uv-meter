# Converts web/index.html into uv_meter/page.h (embedded web page for the XIAO).
# The page is stored gzip-compressed so the phone gets it about 3x faster.
# Usage (from the project folder):
#   powershell -ExecutionPolicy Bypass -File tools\build_page.ps1
# Kept ASCII-only on purpose: Windows PowerShell 5.1 misreads UTF-8 scripts without a BOM.
$root = Split-Path $PSScriptRoot -Parent
$src  = Join-Path $root 'web\index.html'
$dst  = Join-Path $root 'uv_meter\page.h'

$bytes = [IO.File]::ReadAllBytes($src)

# gzip
$ms = New-Object IO.MemoryStream
$gz = New-Object IO.Compression.GZipStream($ms, [IO.Compression.CompressionMode]::Compress)
$gz.Write($bytes, 0, $bytes.Length)
$gz.Close()
$z = $ms.ToArray()

# C array text, 16 bytes per line
$sb = New-Object Text.StringBuilder
for ($i = 0; $i -lt $z.Length; $i++) {
  if ($i % 16 -eq 0) { [void]$sb.Append("`n  ") }
  [void]$sb.Append(('0x{0:x2},' -f $z[$i]))
}

$nl = "`n"
$out = '// =============================================================' + $nl +
       '//  page.h - web page shown on the phone (GENERATED FILE - do not edit)' + $nl +
       '//  Source: web/index.html  ->  regenerate with tools/build_page.ps1' + $nl +
       '//  Stored gzip-compressed; sent with "Content-Encoding: gzip".' + $nl +
       '// =============================================================' + $nl +
       '#pragma once' + $nl + $nl +
       ('const size_t PAGE_GZ_LEN = {0};' -f $z.Length) + $nl +
       'const uint8_t PAGE_GZ[] PROGMEM = {' + $sb.ToString() + $nl + '};' + $nl

[IO.File]::WriteAllText($dst, $out, (New-Object Text.UTF8Encoding($false)))
"page.h written: html {0:N0} bytes -> gzip {1:N0} bytes" -f $bytes.Length, $z.Length
