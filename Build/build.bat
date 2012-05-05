cmake -Wno-dev -G "Visual Studio 10" -DCMAKE_BUILD_TYPE=Release ../
devenv /build Release /project generated_files generated_files.vcxproj 
cmake -Wno-dev -G "Visual Studio 10" -DCMAKE_BUILD_TYPE=Release ../
devenv /build Release ServerSide.sln 
