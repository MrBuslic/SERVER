mkdir %1
cd Zaglushki
call make_chops.bat %1
xcopy /I /Y %1 ..\%1
cd ..
mkdir TLB
qmake -tp vc
devenv /build %1 /project common common.vcxproj
copy %1\common.tlb TLB\common.tlb