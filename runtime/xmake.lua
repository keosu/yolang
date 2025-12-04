-- Yolang Runtime Library (libyort)
target("yort")
    set_kind("static")
    add_files("src/*.c")
    add_includedirs("include", {public = true})
    set_targetdir("$(buildir)/runtime")
    
    -- Compile with position independent code for static linking
    add_cflags("-fPIC", "-std=c11")
    
    -- Set output name
    set_basename("yort")
    
    -- Install to bin/runtime for embedding with compiler
    after_build(function (target)
        os.cp(target:targetfile(), path.join("bin", "runtime", "libyort.a"))
    end)

