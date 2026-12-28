yabs:set_language_version("C99")

yabs:add_src_dir("src")
yabs:add_src_dir(".", { recursive = false })

yabs:add_include_dir("src")

yabs:set_output_type("staticlib")
yabs:set_output_name("foolib")
yabs:set_output_dir(yabs.dir("lib", yabs.build_profile()))
