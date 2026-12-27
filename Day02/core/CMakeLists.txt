add_library(core STATIC src/clamp.c)
target_include_directories(core PUBLIC include)
target_compile_features(core PUBLIC c_std_99)
set_target_properties(core PROPERTIES C_EXTENSIONS OFF)
