# Building
- debug: pwsh ./c_build.ps1 -BuildType debug -Build
- release: pwsh ./c_build.ps1 -BuildType release -Build

c_build is an open source build system for c/c++.
The commands that are run on your computer are transparently shown

# Running
run the exe like normal or for convience tack on the -Run flag

- debug: pwsh ./c_build.ps1 -BuildType debug -Run
- release: pwsh ./c_build.ps1 -BuildType release -Run