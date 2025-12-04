set_project("yolang")
set_version("0.0.1")
set_xmakever("2.5.1")

-- 设置允许的构建模式：debug 和 release
set_allowedmodes("debug", "release")
-- 设置默认构建模式为 release
set_defaultmode("release")

-- 添加包依赖
add_requires("spdlog")
add_requires("catch2")

-- 测试配置
if is_mode("debug") then
    set_symbols("debug")
    set_optimize("none")
end

-- 包含测试目录配置
includes("tests")

-- 包含运行时库配置
includes("runtime")

-- 解释器执行环境
target("yointerp")
    set_kind("binary")
    add_files("src/main_interp.cpp")
    add_files("src/frontend/*.cpp")      -- 共享前端解析逻辑
    add_files("src/backend/*.cpp")
    add_files("src/vm/*.cpp")            -- 虚拟机实现
    add_files("src/std/*.cpp")           -- 标准库支持
    add_files("src/utils/*.cpp")         -- 工具类（日志等）
    add_includedirs("include")
    add_packages("spdlog")
    set_targetdir("bin")

-- 编译器核心命令行工具
target("yolangc")
    set_kind("binary")
    add_files("src/main_compiler.cpp")
    add_files("src/frontend/*.cpp")      -- 前端：词法、语法分析
    add_files("src/backend/*.cpp")       -- 后端：中间代码生成
    add_files("src/std/*.cpp")           -- 标准库支持
    add_files("src/utils/*.cpp")         -- 工具类（日志等）
    
    -- 定义 HAS_LLVM 宏以启用 LLVM 相关代码
    add_defines("HAS_LLVM")
    -- 手动链接 LLVM-18
    add_syslinks("LLVM-18")
    add_linkdirs("/usr/lib/llvm-18/lib")
    add_includedirs("/usr/lib/llvm-18/include")
    add_cxflags("-std=c++17", "-fexceptions", "-funwind-tables", 
                "-D_GNU_SOURCE", "-D__STDC_CONSTANT_MACROS", 
                "-D__STDC_FORMAT_MACROS", "-D__STDC_LIMIT_MACROS")
    
    add_includedirs("include")
    add_packages("spdlog")
    set_targetdir("bin")

-- 主程序入口（带 LLVM 支持的完整编译器）
target("yolang")
    set_kind("binary")
    add_files("src/main_compiler_exec.cpp") -- 主函数入口
    add_files("src/frontend/*.cpp")
    add_files("src/backend/*.cpp")
    add_files("src/std/*.cpp")
    add_files("src/utils/*.cpp")         -- 工具类（日志等）
    
    -- 定义 HAS_LLVM 宏以启用 LLVM 相关代码
    add_defines("HAS_LLVM")
    -- 手动链接 LLVM-18
    add_syslinks("LLVM-18")
    add_linkdirs("/usr/lib/llvm-18/lib")
    add_includedirs("/usr/lib/llvm-18/include")
    add_cxflags("-std=c++17", "-fexceptions", "-funwind-tables", 
                "-D_GNU_SOURCE", "-D__STDC_CONSTANT_MACROS", 
                "-D__STDC_FORMAT_MACROS", "-D__STDC_LIMIT_MACROS")
    
    add_includedirs("include")
    add_packages("spdlog")
    set_targetdir("bin")