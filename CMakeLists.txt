check_include_file_cxx(stdint.h HAVE_STDINT_H)

if(HAVE_STDINT_H)
    add_definitions(-DHAVE_STDINT_H)
endif()

set(examples_as_tests_sources)

if(${ENABLE_EXAMPLES})
    set(examples_as_tests_sources
        #test/airborne-examples-test-suite.cc
    )
endif()

build_lib(
    LIBNAME airborne

    SOURCE_FILES
        model/airborne.cc
        model/airborne-header.cc
        model/airborne-client.cc
        model/airborne-sink.cc
        helper/airborne-helper.cc

    HEADER_FILES
        model/airborne.h
        model/airborne-header.h
        model/airborne-client.h
        model/airborne-sink.h
        helper/airborne-helper.h

    LIBRARIES_TO_LINK
        ${libcore}
        ${libnetwork}
        ${libinternet}
        ${libmobility}
        ${libpoint-to-point}
        ${libapplications}

    TEST_SOURCES
        test/airborne-test-suite.cc
        ${examples_as_tests_sources}
)
