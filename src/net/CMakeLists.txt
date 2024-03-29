add_library(net STATIC server.cc transport/tcp.cc)
sc_target(net)
target_sources(
    net PUBLIC FILE_SET net TYPE CXX_MODULES

    FILES
    listener.ccm
    listener_impl.ccm
    proto.ccm
    proto/echo.ccm
    server.ccm
    transport.ccm
    transport/tcp.ccm
)
target_link_libraries(net PRIVATE io lib)

if (BUILD_TESTING)
    add_subdirectory(test)
endif()
