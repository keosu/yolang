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

-- 尝试自动查找LLVM
if is_plat("linux") then
    -- Linux: 使用llvm-config自动检测
    add_requires("llvm", {optional = true, system = true})
elseif is_plat("windows") then
    -- Windows: 尝试使用xmake包或系统安装
    add_requires("llvm", {optional = true})
elseif is_plat("macosx") then
    -- macOS: 使用Homebrew的LLVM
    add_requires("llvm", {optional = true, system = true})
end

-- 测试配置
if is_mode("debug") then
    set_symbols("debug")
    set_optimize("none")
end

-- 包含测试目录配置
includes("tests")

-- 包含运行时库配置
includes("runtime")

-- LLVM配置辅助函数
function configure_llvm(target_name)
    target(target_name)
        add_defines("HAS_LLVM")
        add_cxxflags("-std=c++17", "-fexceptions")
        
        -- 平台特定配置
        if is_plat("linux") then
            -- Linux: 尝试使用llvm-config
            add_cxxflags("-D_GNU_SOURCE", "-D__STDC_CONSTANT_MACROS", 
                        "-D__STDC_FORMAT_MACROS", "-D__STDC_LIMIT_MACROS")
            -- 尝试自动检测LLVM
            if os.exists("/usr/lib/llvm-18") then
                add_syslinks("LLVM-18")
                add_linkdirs("/usr/lib/llvm-18/lib")
                add_includedirs("/usr/lib/llvm-18/include")
            elseif os.exists("/usr/lib/llvm-17") then
                add_syslinks("LLVM-17")
                add_linkdirs("/usr/lib/llvm-17/lib")
                add_includedirs("/usr/lib/llvm-17/include")
            else
                -- 尝试使用xmake包
                add_packages("llvm")
            end
        elseif is_plat("windows") then
            -- Windows配置
            add_defines("_CRT_SECURE_NO_WARNINGS")
            add_packages("llvm")
        elseif is_plat("macosx") then
            -- macOS配置
            add_packages("llvm")
        end
        
        add_includedirs("include")
        add_packages("spdlog")
        set_targetdir("bin")
    target_end()
end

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

configure_llvm("yolangc")

-- 主程序入口（带 LLVM 支持的完整编译器 + JIT）
target("yolang")
    set_kind("binary")
    add_files("src/main_compiler_exec.cpp") -- 主函数入口
    add_files("src/frontend/*.cpp")
    add_files("src/backend/*.cpp")
    add_files("src/jit/*.cpp")           -- JIT引擎
    add_files("src/std/*.cpp")
    add_files("src/utils/*.cpp")         -- 工具类（日志等）
    
    -- Link runtime library for JIT symbol resolution
    add_deps("yort")
    add_files("$(buildir)/runtime/libyort.a")

configure_llvm("yolang")