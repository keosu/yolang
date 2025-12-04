-- Yolang Runtime Library (libyort)
target("yort")
    set_kind("static")
    add_files("src/*.c")
    add_includedirs("include", {public = true})
    set_targetdir("$(buildir)/runtime")
    
    -- Compile with position independent code for static linking
    add_cflags("-std=c11")
    
    -- Platform-specific flags
    if is_plat("linux", "macosx") then
        add_cflags("-fPIC")
    elseif is_plat("windows") then
        add_defines("_CRT_SECURE_NO_WARNINGS")
    end
    
    -- Set output name
    set_basename("yort")
    
    -- Install to bin/runtime for embedding with compiler
    after_build(function (target)
        local ext = is_plat("windows") and ".lib" or ".a"
        local libname = "libyort" .. ext
        os.mkdir(path.join("bin", "runtime"))
        os.cp(target:targetfile(), path.join("bin", "runtime", libname))
    end)

