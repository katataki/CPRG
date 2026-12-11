set WORKSPACE=..\
set LUBAN_DLL=%WORKSPACE%\Plugins\Luban\Luban.dll
set CONF_ROOT=.

dotnet %LUBAN_DLL% ^
    -t all ^
    -d bin ^
	-c cpp-sharedptr-bin ^
    --conf %CONF_ROOT%\luban.conf ^
	-x outputCodeDir=%WORKSPACE%\Source\CRPG\Luban\Generated^
    -x outputDataDir=%WORKSPACE%\Content\Data\LubanGenerated

pause