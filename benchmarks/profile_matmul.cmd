@echo off
setlocal
pushd "%~dp0.." || exit /b 1

if not exist build\Release\benchmark_matmul.exe (
    echo Build benchmark_matmul in Release mode first.
    popd
    exit /b 1
)

for %%O in (ikj ijk) do (
    call :capture %%O 64 10000 || goto :failed
    call :capture %%O 512 15 || goto :failed
    call :capture %%O 768 10 || goto :failed
    call :capture %%O 1024 5 || goto :failed
)

popd
exit /b 0

:capture
set "trace=build\pmu-%1-%2.etl"
set "output=build\pmu-%1-%2.txt"
if exist "%trace%" (
    echo Trace already exists: %trace%
    exit /b 1
)
echo Profiling %1 at size %2, repetitions %3
xperf -on proc_thread+loader+pmc_profile -pmcprofile DcacheMisses,TotalCycles,InstructionRetired -f "%trace%"
if errorlevel 1 exit /b 1
build\Release\benchmark_matmul.exe %1 %2 %3 > "%output%"
set "benchmark_exit=%errorlevel%"
xperf -stop
if errorlevel 1 exit /b 1
type "%output%"
exit /b %benchmark_exit%

:failed
echo Profiling stopped after an error. Check the message above.
popd
exit /b 1
