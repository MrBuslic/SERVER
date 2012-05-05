cd cbk_pkodll
devenv /build %1 /project cbk_pkodll RomChipDll.vcxproj
copy %1\cbk_pko.dll ..\CBKbuild
copy %1\cbk_pko.lib ..\CBKbuild
cd ..
cd CBKFlash
devenv /build %1 /project CBKFlash CBKFlash.vcxproj
copy %1\CBKFlash.dll ..\CBKbuild
copy %1\CBKFlash.lib ..\CBKbuild
cd ..

