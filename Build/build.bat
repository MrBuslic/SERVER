cmake -Wno-dev -G "Visual Studio 10" -DCMAKE_BUILD_TYPE=%1 ../
devenv /build %1 /project generated_files generated_files.vcxproj 
cmake -Wno-dev -G "Visual Studio 10" -DCMAKE_BUILD_TYPE=%1 ../
devenv /build %1 ServerSide.sln 
