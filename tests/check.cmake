if(NOT DEFINED PROGRAM OR NOT DEFINED SAMPLE OR NOT DEFINED PREFIX)
    message(FATAL_ERROR "PROGRAM, SAMPLE and PREFIX must be supplied")
endif()

# Keep test data in the build tree. No shell redirection is needed.
if(SAMPLE STREQUAL "five")
    set(input_file "${CMAKE_CURRENT_LIST_DIR}/../data/C1.txt")
    file(READ "${CMAKE_CURRENT_LIST_DIR}/five.expected" expected)
    string(REPLACE "@PREFIX@" "${PREFIX}" expected "${expected}")
else()
    set(input_file "${CMAKE_CURRENT_BINARY_DIR}/${SAMPLE}.in")
    if(SAMPLE STREQUAL "empty")
        set(input "")
        set(expected "LINES=0\n")
    elseif(SAMPLE STREQUAL "blank")
        set(input "\n")
        set(expected "${PREFIX} \nLINES=1\n")
    elseif(SAMPLE STREQUAL "no_final_lf")
        set(input "TEMP;85")
        set(expected "${PREFIX} TEMP;85\nLINES=1\n")
    elseif(SAMPLE STREQUAL "crlf")
        set(input "TEMP;85\r\nTEMP;86\r\n")
        set(expected "${PREFIX} TEMP;85\n${PREFIX} TEMP;86\nLINES=2\n")
    else()
        message(FATAL_ERROR "Unknown sample: ${SAMPLE}")
    endif()
    file(WRITE "${input_file}" "${input}")
endif()

execute_process(
    COMMAND "${PROGRAM}"
    INPUT_FILE "${input_file}"
    OUTPUT_VARIABLE actual
    ERROR_VARIABLE errors
    RESULT_VARIABLE status
)
if(NOT "${status}" STREQUAL "0" OR NOT "${errors}" STREQUAL "" OR NOT "${actual}" STREQUAL "${expected}")
    message(FATAL_ERROR "Exit ${status}\n${errors}\nExpected:\n${expected}Actual:\n${actual}")
endif()
