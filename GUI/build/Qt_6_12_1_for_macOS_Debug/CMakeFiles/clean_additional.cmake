# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "Ass3_autogen"
  "CMakeFiles/Ass3_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/Ass3_autogen.dir/ParseCache.txt"
  )
endif()
