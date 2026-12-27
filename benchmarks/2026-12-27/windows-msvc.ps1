# Run in a VS Developer PowerShell in a scratch directory with the crc-final
# source and CI patches applied. Place the base namb/namb_reader.c in base.c.
$ErrorActionPreference='Stop'
$PSNativeCommandUseErrorActionPreference=$true
$bench=(Get-Content -Raw 'bench_crc.c').Replace('#include <time.h>','#include <windows.h>')
$clock = @'
static double ns(void){
    static LARGE_INTEGER rate;
    LARGE_INTEGER tick;
    if (!rate.QuadPart) assert(QueryPerformanceFrequency(&rate));
    assert(QueryPerformanceCounter(&tick));
    return tick.QuadPart*(1e9/rate.QuadPart);
}
'@
$bench = $bench -replace '(?s)static double ns\(void\)\{.*?\}', $clock
Set-Content -LiteralPath 'msvc_crc.c' -Value $bench -Encoding utf8NoBOM
$flags='/nologo','/std:c11','/O2','/utf-8','/MP1','/W3','/WX','/D_CRT_SECURE_NO_WARNINGS','/Inamb'
cl @flags /Dnamb_parse=stock_parse /Dnamb_verify_crc=stock_verify_crc /Dnamb_status_str=stock_status_str /Dnamb_check_a2lite=stock_check_a2lite /Dnamb_check_a2full=stock_check_a2full /c base.c
cl @flags /c namb/namb_reader.c
cl @flags msvc_crc.c base.obj namb_reader.obj /Fetimings.exe /link /INCREMENTAL:NO
(Get-Item -LiteralPath (Get-Command cl.exe).Source).VersionInfo.ProductVersion
(Get-CimInstance Win32_Processor).Name
$captures = (Get-ChildItem 'test/captures/*.namb' | Sort-Object Name).FullName
if ($captures.Length -ne 14){throw 'unexpected captures'}
1..3 | ForEach-Object { ./timings.exe weights/a2lite.namb weights/a2full.namb @captures }
