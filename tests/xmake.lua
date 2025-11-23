-- Test utilities configuration
target("debug_ast")
    set_kind("binary")
    add_files("src/debug_ast.cpp")
    add_files("../src/frontend/lexer.cpp")
    add_files("../src/frontend/parser.cpp")
    add_files("../src/frontend/token.cpp")
    add_includedirs("../include")
    set_targetdir("../bin")

target("lexer_test")
    set_kind("binary")
    add_files("src/lexer_test.cpp")
    add_files("../src/frontend/lexer.cpp")
    add_files("../src/frontend/token.cpp")
    add_includedirs("../include")
    set_targetdir("../bin")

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