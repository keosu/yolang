-- Test configuration for Yolang
-- Catch2 is required for testing

add_requires("catch2")
add_requires("spdlog")

-- Unit tests with Catch2
target("unit_tests")
    set_kind("binary")
    set_default(false)
    add_packages("catch2", "spdlog")
    add_files("unit/*.cpp")
    add_files("../src/frontend/*.cpp")
    add_files("../src/backend/*.cpp")
    add_files("../src/vm/*.cpp")
    add_files("../src/std/*.cpp")
    add_files("../src/utils/*.cpp")
    add_includedirs("../include")
    set_targetdir("$(builddir)/tests")
    
    -- Register multiple test groups by tags
    add_tests("lexer", {
        run_timeout = 5000,
        runargs = {"[lexer]"},
        pass_outputs = ".*All tests passed.*"
    })
    
    add_tests("parser", {
        run_timeout = 5000,
        runargs = {"[parser]"},
        pass_outputs = ".*All tests passed.*"
    })
    
    add_tests("syntax", {
        run_timeout = 5000,
        runargs = {"[syntax]"},
        pass_outputs = ".*All tests passed.*"
    })
    
    add_tests("control_flow", {
        run_timeout = 5000,
        runargs = {"[control_flow]"},
        pass_outputs = ".*All tests passed.*"
    })
    
    add_tests("function", {
        run_timeout = 5000,
        runargs = {"[function]"},
        pass_outputs = ".*All tests passed.*"
    })
    
    add_tests("error", {
        run_timeout = 5000,
        runargs = {"[error]"},
        pass_outputs = ".*All tests passed.*"
    })
    
    add_tests("compiler", {
        run_timeout = 5000,
        runargs = {"[compiler]"},
        pass_outputs = ".*All tests passed.*"
    })
    
    add_tests("vm", {
        run_timeout = 5000,
        runargs = {"[vm]"},
        pass_outputs = ".*All tests passed.*"
    })
    
    add_tests("stdlib", {
        run_timeout = 5000,
        runargs = {"[stdlib]"},
        pass_outputs = ".*All tests passed.*"
    })
    
    add_tests("datastructures", {
        run_timeout = 5000,
        runargs = {"[datastructures]"},
        pass_outputs = ".*All tests passed.*"
    })
    
    after_build(function (target)
        print("Unit tests built: " .. target:targetfile())
    end)

-- Integration tests with Catch2
target("integration_tests")
    set_kind("binary")
    set_default(false)
    add_packages("catch2", "spdlog")
    add_files("integration/*.cpp")
    add_files("../src/frontend/*.cpp")
    add_files("../src/backend/*.cpp")
    add_files("../src/vm/*.cpp")
    add_files("../src/std/*.cpp")
    add_files("../src/utils/*.cpp")
    add_includedirs("../include")
    set_targetdir("$(builddir)/tests")
    
    add_tests("e2e", {
        run_timeout = 5000,
        runargs = {"[e2e]"},
        pass_outputs = ".*test cases.*passed.*"
    })
    
    after_build(function (target)
        print("Integration tests built: " .. target:targetfile())
    end)
