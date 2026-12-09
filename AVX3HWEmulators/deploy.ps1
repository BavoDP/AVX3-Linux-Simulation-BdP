param(
    [string]$Target = 'bavodepauw@172.30.190.49',
    [string]$RemoteDir = 'jcu'
)

$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot

$out = Join-Path $PSScriptRoot 'out\jcu'
dotnet publish Content\AVX3.JCUEmulatorConsole -c Debug -r linux-x64 --self-contained false -p:UseAppHost=false -o $out
if ($LASTEXITCODE -ne 0) { throw 'publish failed' }

ssh $Target "mkdir -p ~/$RemoteDir"
if ($LASTEXITCODE -ne 0) { throw 'ssh failed' }

scp -r "$out\*" "${Target}:~/$RemoteDir/"
if ($LASTEXITCODE -ne 0) { throw 'scp failed' }

Write-Host "Deployed to ${Target}:~/$RemoteDir"
