
find_program(MAKE_EXE NAMES gmake make REQUIRED)

# avx3_codegen(<target>
#     [MAKEFILE <file>]       # default GenerateCode.mk, relative to WORKDIR
#     [WORKDIR <dir>]         # default CMAKE_CURRENT_SOURCE_DIR
#     [GOAL <make goal>]      # default all
#     [OUTPUTS <files>...])   # marked GENERATED
function(avx3_codegen target)
  cmake_parse_arguments(ARG "" "MAKEFILE;WORKDIR;GOAL" "OUTPUTS" ${ARGN})

  if(NOT ARG_OUTPUTS)
      message(FATAL_ERROR "avx3_codegen(${target}): OUTPUTS is empty")
  endif()
  if(NOT ARG_MAKEFILE)
    set(ARG_MAKEFILE GenerateCode.mk)
  endif()
  if(NOT ARG_WORKDIR)
    set(ARG_WORKDIR ${CMAKE_CURRENT_SOURCE_DIR})
  endif()
  if(NOT ARG_GOAL)
    set(ARG_GOAL all)
  endif()

  add_custom_target(${target}_codegen
    COMMAND ${MAKE_EXE} -w -f ${ARG_MAKEFILE} ${ARG_GOAL} PYTHON=python3 DOXYGEN=doxygen
    WORKING_DIRECTORY ${ARG_WORKDIR}
    COMMENT "Code generation: ${target} (${ARG_MAKEFILE})"
    VERBATIM)

  if(ARG_OUTPUTS)
    set_source_files_properties(${ARG_OUTPUTS} PROPERTIES GENERATED TRUE)
  endif()
  add_dependencies(${target} ${target}_codegen)
endfunction()
