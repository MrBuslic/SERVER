mkdir %1
cd Zaglushki
call make_chops.bat %1
xcopy /I /Y %1 ..\srv1\%1
xcopy /I /Y %1 ..\srv2\%1
cd ..

cd TZ\WordParser
call build
cd ..\.. 
rmdir /S /Q interfaces 
xcopy /I /Y TZ\WordParser\interfaces interfaces 
xcopy /I /Y TZ\WordParser\Операторы Операторы 
copy TZ\WordParser\tables.cpp table.cpp
copy TZ\WordParser\kiak_tables.cpp kiak_table.cpp
copy TZ\WordParser\OKReader.cpp OKReader.cpp

cd TZ\WordParser\xmlValidator
qmake -tp vc
devenv /build release /project xmlParser xmlParser.vcxproj
"xmlValidator\release\xmlParser.exe" Directives\directive.xml
cd ..\..\..

mkdir TLB 
cd CBK 
call build.bat %1 
cd .. 
copy CBK\CBKBuild\*.dll %1 

cd COMMonitor 
call make_tlb.bat %1 
cd ..

rem set QMAKESPEC=win32-msvc2010
qmake -tp vc comapp.pro
devenv /build %1 /project comapp comapp.vcxproj
copy srv1\%1\.obj\comapp.tlb TLB\comapp.tlb

qmake -tp vc comapp2.pro
devenv /build %1 /project comapp2 comapp2.vcxproj
copy srv2\%1\.obj\comapp2.tlb TLB\comapp2.tlb