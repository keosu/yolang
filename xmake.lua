add_rules("mode.debug", "mode.release")

set_languages("c++17")

-- Include tests subdirectory
includes("tests")

-- Main yolang compiler (with LLVM support)
target("yolang")
    set_kind("binary")
    add_includedirs("include")
    set_targetdir("bin")
    add_files("src/frontend/*.cpp")
    add_files("src/vm/*.cpp")
    add_files("src/backend/*.cpp")
    add_files("src/std/*.cpp")
    add_files("src/main_compiler.cpp")
    
    add_defines("HAS_LLVM")
    add_includedirs("/usr/lib/llvm-18/include")
    add_linkdirs("/usr/lib/llvm-18/lib")
    add_links("LLVM-18")

-- Compiler that generates executable binaries
target("yolangc")
    set_kind("binary")
    add_includedirs("include")
    set_targetdir("bin")
    add_files("src/frontend/*.cpp")
    add_files("src/vm/*.cpp")
    add_files("src/backend/*.cpp")
    add_files("src/std/*.cpp")
    add_files("src/main_compiler_exec.cpp")
    
    add_defines("HAS_LLVM")
    add_includedirs("/usr/lib/llvm-18/include")
    add_linkdirs("/usr/lib/llvm-18/lib")
    add_links("LLVM-18")

-- Interpreter-only version
target("yointerp")
    set_kind("binary")
    add_includedirs("include")
    set_targetdir("bin")
    add_files("src/frontend/*.cpp")
    add_files("src/vm/*.cpp")
    add_files("src/backend/*.cpp")
    add_files("src/std/*.cpp")
    add_files("src/main_interp.cpp")