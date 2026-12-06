<#
.SYNOPSIS
    Formats the C++ files in Source/ with clang-format, using the repo's .clang-format.

.DESCRIPTION
    Default: rewrites every .h/.cpp in Source/ in place.
    -Check:  changes nothing, only reports files that are not formatted
             (same check as the "Format check" CI workflow). Exits with 1 if any are found.
    -Staged: used by the pre-commit hook (Scripts/Hooks/pre-commit). Looks only at the
             staged .h/.cpp files, formats the ones that need it and stages them again.
             If such a file also has unstaged changes, it stops the commit instead,
             so that those changes are not committed by accident.

    clang-format is looked up in this order:
      1. the CLANG_FORMAT environment variable (full path to clang-format.exe)
      2. clang-format on PATH
      3. the copy bundled with the latest Visual Studio (VC\Tools\Llvm\x64\bin)

.EXAMPLE
    .\Scripts\Format.ps1
.EXAMPLE
    .\Scripts\Format.ps1 -Check
#>
param(
    [switch]$Check,
    [switch]$Staged
)

# Not 'Stop': in Windows PowerShell 5.1 that turns any stderr output of git or
# clang-format (even a harmless warning) into a fatal error. Exit codes are checked instead.
$ErrorActionPreference = 'Continue'
$RepoRoot = Split-Path -Parent $PSScriptRoot
Set-Location $RepoRoot

function Find-ClangFormat
{
    if ($env:CLANG_FORMAT -and (Test-Path $env:CLANG_FORMAT))
    {
        return $env:CLANG_FORMAT
    }

    $OnPath = Get-Command clang-format -ErrorAction SilentlyContinue
    if ($OnPath)
    {
        return $OnPath.Source
    }

    $VsWhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    if (Test-Path $VsWhere)
    {
        $VsPath = & $VsWhere -latest -prerelease -property installationPath
        if ($VsPath)
        {
            $Bundled = Join-Path $VsPath 'VC\Tools\Llvm\x64\bin\clang-format.exe'
            if (Test-Path $Bundled)
            {
                return $Bundled
            }
        }
    }

    return $null
}

function Test-Formatted([string]$Path)
{
    & $ClangFormat --style=file --dry-run --Werror $Path 2>$null
    return ($LASTEXITCODE -eq 0)
}

$ClangFormat = Find-ClangFormat
if (-not $ClangFormat)
{
    Write-Host 'clang-format not found. Install the "C++ Clang tools" Visual Studio component, add clang-format to PATH, or set CLANG_FORMAT.' -ForegroundColor Red
    exit 1
}

# ---------------------------------------------------------------------------
# -Staged: pre-commit hook mode
# ---------------------------------------------------------------------------
if ($Staged)
{
    # Added, copied, modified or renamed files only (deleted files have nothing to format).
    $StagedFiles = @(git diff --cached --name-only --diff-filter=ACMR -- 'Source/*.h' 'Source/*.cpp')
    if ($StagedFiles.Count -eq 0)
    {
        exit 0
    }

    $Reformatted = @()
    $Blocked = @()

    foreach ($File in $StagedFiles)
    {
        if (Test-Formatted $File)
        {
            continue
        }

        $HasUnstagedChanges = @(git diff --name-only -- $File).Count -gt 0
        if ($HasUnstagedChanges)
        {
            $Blocked += $File
            continue
        }

        & $ClangFormat --style=file -i $File
        git add -- $File
        $Reformatted += $File
    }

    if ($Reformatted.Count -gt 0)
    {
        Write-Host "[pre-commit] clang-format fixed and re-staged $($Reformatted.Count) file(s):" -ForegroundColor Yellow
        $Reformatted | ForEach-Object { Write-Host "  $_" -ForegroundColor Yellow }
    }

    if ($Blocked.Count -gt 0)
    {
        Write-Host '[pre-commit] Commit stopped. These files are not formatted and also have unstaged changes,' -ForegroundColor Red
        Write-Host '[pre-commit] so they cannot be fixed without committing those changes too:' -ForegroundColor Red
        $Blocked | ForEach-Object { Write-Host "  $_" -ForegroundColor Red }
        Write-Host '[pre-commit] Stage or discard the other changes (or run .\Scripts\Format.ps1), then commit again.'
        exit 1
    }

    exit 0
}

# ---------------------------------------------------------------------------
# Whole Source/ folder: format in place, or -Check only
# ---------------------------------------------------------------------------
Write-Host "Using: $ClangFormat"
Write-Host (& $ClangFormat --version)

$Files = Get-ChildItem (Join-Path $RepoRoot 'Source') -Recurse -File -Include *.h, *.cpp
$Failed = @()

foreach ($File in $Files)
{
    $Relative = $File.FullName.Substring($RepoRoot.Length + 1)

    if ($Check)
    {
        # clang-format prints the offending lines to stderr; let them show in the console.
        & $ClangFormat --style=file --dry-run --Werror $File.FullName
    }
    else
    {
        & $ClangFormat --style=file -i $File.FullName
    }

    if ($LASTEXITCODE -ne 0)
    {
        $Failed += $Relative
    }
}

Write-Host ''
if ($Check)
{
    if ($Failed.Count -gt 0)
    {
        Write-Host "$($Failed.Count) of $($Files.Count) file(s) need formatting:" -ForegroundColor Red
        $Failed | ForEach-Object { Write-Host "  $_" -ForegroundColor Red }
        Write-Host 'Run .\Scripts\Format.ps1 to fix them.'
        exit 1
    }
    Write-Host "All $($Files.Count) file(s) are formatted." -ForegroundColor Green
}
else
{
    if ($Failed.Count -gt 0)
    {
        Write-Host "clang-format failed on $($Failed.Count) file(s):" -ForegroundColor Red
        $Failed | ForEach-Object { Write-Host "  $_" -ForegroundColor Red }
        exit 1
    }
    Write-Host "Formatted $($Files.Count) file(s). Review the changes with: git diff" -ForegroundColor Green
}
