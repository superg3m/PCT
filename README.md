# Building
c_build is an open source build system for c/c++.
The commands that are run on your computer are transparently shown

- debug: pwsh ./c_build.ps1 -BuildType debug -Build
- release: pwsh ./c_build.ps1 -BuildType release -Build


# Running
run the exe like normal or for convience tack on the -Run flag

- debug: pwsh ./c_build.ps1 -BuildType debug -Run
- release: pwsh ./c_build.ps1 -BuildType release -Run

# Testing 
```
pc: ProjectConfig = ProjectConfig(
    project_name = "pct",
    project_dependencies = [],
    project_debug_with_visual_studio = True,
    project_executable_names = [
        ("print_thread.exe", True), 
        ("prog4.exe 8 15 12", True), 
        ("ai_common_deadlock.exe", False), 
        ("ai_nested_deadlock.exe", False),
        ("ai_branch_deadlock.exe", False)
    ]
)

The project_executable_names values represent (executable_name, should_execute_successfully)
should_execute_successfully is determined by if the executable produced a zero return code and no exceptions
```