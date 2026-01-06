
add_rules("mode.debug", "mode.release", "plugin.compile_commands.autoupdate")
add_requires("raylib", "fmt", "opencv")
set_version("1.0.1")

target("pickle")
    set_kind("binary")
    set_languages("c++23")
    add_ldflags("-mwindows")
    add_packages("raylib", "fmt", "opencv")
    add_files("src/*.cpp")
    after_build(function(target)
        os.exec("editbin.exe /SUBSYSTEM:WINDOWS " .. target:targetfile())
    end)
    before_install(function(target)
        print("[RUN MAKE GUI; make sure to use deveoper comand promnpt]")
        os.exec("editbin.exe /SUBSYSTEM:WINDOWS " .. target:targetfile())
        print("[DONE MAKE GUI]")
    end)
includes("@builtin/xpack")
xpack("pickle-installer")
     set_formats("nsis")
     set_title("Pickle")
     set_author("René Descartes Muala")
     set_description("A simple color picker.")
     set_homepage("https://github.com/renemuala/pickle")
     set_licensefile("LICENSE.md")
     add_targets("pickle")
     add_installfiles("src/(assets/*.png)", {prefixdir = "images"})
     add_sourcefiles("(src/**)")
     set_iconfile("src/assets/favicon.ico")
    add_components("CreateShortCut")
     after_installcmd(function (package, batchcmds)
         batchcmds:mkdir(package:installdir("resources"))
         batchcmds:cp("src/assets/*.txt", package:installdir("resources"), {rootdir = "src"})
         batchcmds:cp("src/assets/favicon.ico",  "favicon.ico", {rootdir = "src"})
         batchcmds:mkdir(package:installdir("stub"))
     end)

     after_uninstallcmd(function (package, batchcmds)
         batchcmds:rmdir(package:installdir("resources"))
         batchcmds:rmdir(package:installdir("stub"))
     end)

xpack_component("CreateShortCut")
     set_default(true)
     set_title("Create Shortcut")
     set_description("creates shortcut on desktop and menus.")
      on_installcmd(function (component, batchcmds)
    batchcmds:rawcmd("nsis", [[
     ; Set the working directory for the shortcuts to the installation directory
    SetOutPath "$INSTDIR"

    ; Create a shortcut in the Start Menu Programs folder
    CreateDirectory "$SMPROGRAMS\Pickle"
    CreateShortCut "$SMPROGRAMS\Pickle\Pickle.lnk" "$INSTDIR\bin\pickle.exe" "" "$INSTDIR\bin\favicon.ico" 0

    ; Create a shortcut on the Desktop
    CreateShortCut "$DESKTOP\Pickle.lnk" "$INSTDIR\bin\pickle.exe" "" "$INSTDIR\bin\favicon.ico" 0
     ]])
     end)
--[[
includes("plugin.xpack")
xpack("my_package")
    set_formats("nsis") -- For Windows, or "runself" for Linux/macOS
    set_version("1.0.0")
    set_title("My App 1.0.0")
    set_author("Author Name")
    
    -- Specify the files to include in the installer
    -- add_sourcefiles("src/main.cpp", "main.cpp")
    add_installfiles("$(buildir)/$(plat)/$(arch)/release/target_file", "bin/")
    
    -- Optional: Automatic packaging of build targets
    add_targets("pickle")
    ]]
--
-- If you want to known more usage about xmake, please see https://xmake.io
--
-- ## FAQ
--
-- You can enter the project directory firstly before building project.
--
--   $ cd projectdir
--
-- 1. How to build project?
--
--   $ xmake
--
-- 2. How to configure project?
--
--   $ xmake f -p [macosx|linux|iphoneos ..] -a [x86_64|i386|arm64 ..] -m [debug|release]
--
-- 3. Where is the build output directory?
--
--   The default output directory is `./build` and you can configure the output directory.
--
--   $ xmake f -o outputdir
--   $ xmake
--
-- 4. How to run and debug target after building project?
--
--   $ xmake run [targetname]
--   $ xmake run -d [targetname]
--
-- 5. How to install target to the system directory or other output directory?
--
--   $ xmake install
--   $ xmake install -o installdir
--
-- 6. Add some frequently-used compilation flags in xmake.lua
--
-- @code
--    -- add debug and release modes
--    add_rules("mode.debug", "mode.release")
--
--    -- add macro definition
--    add_defines("NDEBUG", "_GNU_SOURCE=1")
--
--    -- set warning all as error
--    set_warnings("all", "error")
--
--    -- set language: c99, c++11
--    set_languages("c99", "c++11")
--
--    -- set optimization: none, faster, fastest, smallest
--    set_optimize("fastest")
--
--    -- add include search directories
--    add_includedirs("/usr/include", "/usr/local/include")
--
--    -- add link libraries and search directories
--    add_links("tbox")
--    add_linkdirs("/usr/local/lib", "/usr/lib")
--
--    -- add system link libraries
--    add_syslinks("z", "pthread")
--
--    -- add compilation and link flags
--    add_cxflags("-stdnolib", "-fno-strict-aliasing")
--    add_ldflags("-L/usr/local/lib", "-lpthread", {force = true})
--
-- @endcode
--

