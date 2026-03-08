function(textstats_enable_sanitizers target_name)
    if(NOT TEXTSTATS_ENABLE_SANITIZERS)
        return()
    endif()

    if(MSVC)
        return()
    endif()

    target_compile_options(${target_name} PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(${target_name} PRIVATE -fsanitize=address,undefined)
endfunction()
