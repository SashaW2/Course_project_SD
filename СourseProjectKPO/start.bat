@ECHO OFF
cd /d D:\КПО\Курсовой_проект\СourseProjectKPO\Debug
СourseProjectKPO.exe -in:in.txt -log:log.txt -out:out.txt
cd /d C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build
call vcvarsall.bat x86
cd /d D:\КПО\Курсовой_проект\СourseProjectKPO\СourseProjectKPO
ml.exe /c /coff /Zi generatedCode.asm
link.exe /OPT:NOREF /DEBUG /SUBSYSTEM:CONSOLE generatedCode.obj libucrt.lib kernel32.lib D:\КПО\Курсовой_проект\СourseProjectKPO\Debug\BASLib.lib /OUT:generatedCode.exe
call generatedCode.exe
pause
exit