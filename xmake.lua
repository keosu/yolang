add_rules("mode.debug", "mode.release")

set_languages("c++17")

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

target("debug_ast")
    set_kind("binary")
    add_files("src/debug_ast.cpp")
    add_files("src/frontend/lexer.cpp")
    add_files("src/frontend/parser.cpp")
    add_files("src/frontend/token.cpp")
    add_includedirs("include")

target("lexer_test")
    set_kind("binary")
    add_files("src/lexer_test.cpp")
    add_files("src/frontend/lexer.cpp")
    add_files("src/frontend/token.cpp")
    add_includedirs("include")

-- Test configuration
rule("yolang_test")
    on_test(function (target)
        import("core.project.config")
        import("lib.detect.find_tool")
        
        local workdir = os.projectdir()
        local yolangc = path.join(workdir, "bin", "yolangc")
        
        -- Check if yolangc exists
        if not os.isfile(yolangc) then
            print("yolangc not found, building...")
            os.exec("xmake")
        end
        
        -- Get test file and expected output
        local testfile = target:extraconf("test", "testfile")
        local expected_output = target:extraconf("test", "expected_output")
        
        if not testfile then
            return false
        end
        
        -- Compile test file
        local testname = path.basename(testfile)
        local testexe = path.join(workdir, "test_output", testname)
        
        -- Create test_output directory if it doesn't exist
        os.mkdir(path.join(workdir, "test_output"))
        
        -- Compile the test
        local compile_result = os.execv(yolangc, {path.join(workdir, testfile), testexe})
        if compile_result ~= 0 then
            print("Failed to compile test: " .. testfile)
            return false
        end
        
        -- Run the test
        local run_result = os.iorunv(testexe)
        print("Test output: " .. run_result)
        
        -- Clean up
        os.rm(testexe)
        
        return true
    end)

-- Test targets
target("basic_test")
    set_kind("phony")
    add_rules("yolang_test")
    set_configvar("test", "tests/basic_test.yo")
    on_test(function (target)
        target:extraconf_set("test", "testfile", "tests/basic_test.yo")
    end)

target("math_test")
    set_kind("phony")
    add_rules("yolang_test")
    set_configvar("test", "tests/math_operations_test.yo")
    on_test(function (target)
        target:extraconf_set("test", "testfile", "tests/math_operations_test.yo")
    end)

target("expressions_test")
    set_kind("phony")
    add_rules("yolang_test")
    set_configvar("test", "tests/expressions_test.yo")
    on_test(function (target)
        target:extraconf_set("test", "testfile", "tests/expressions_test.yo")
    end)