add_rules("mode.debug", "mode.release")

set_languages("c++17")

-- Main yolang compiler (with LLVM support)
target("yolang")
    set_kind("binary")
    add_includedirs("include")
    set_targetdir("bin")
    add_files("src/frontend/*.cpp")
    add_files("src/vm/*.cpp")
    add_files("src/std/*.cpp")
    add_files("src/main_compiler.cpp")
    
    -- Check if we're on a system with llvm installed
    on_load(function (target)
        import("lib.detect.find_package")
        local llvm = find_package("llvm")
        if llvm then
            target:add("links", table.unpack(llvm.links or {}))
            target:add("linkdirs", table.unpack(llvm.linkdirs or {}))
            target:add("includedirs", table.unpack(llvm.includedirs or {}))
        end
    end)

-- Interpreter-only version
target("yointerp")
    set_kind("binary")
    add_includedirs("include")
    set_targetdir("bin")
    add_files("src/frontend/*.cpp")
    add_files("src/vm/*.cpp")
    add_files("src/std/*.cpp")
    add_files("src/main_interp.cpp")
    
-- Full interpreter with frontend
target("yofullinterp")
    set_kind("binary")
    add_includedirs("include")
    set_targetdir("bin")
    add_files("src/frontend/*.cpp")
    add_files("src/vm/*.cpp")
    add_files("src/std/*.cpp")
    add_files("src/main_interp.cpp")