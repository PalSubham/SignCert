# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2025 Subham Pal
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.

cmake_minimum_required(VERSION 3.22)

project(SignCert VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Quick)
find_package(botan REQUIRED)

qt_standard_project_setup(REQUIRES 6.12)

qt_add_executable(SignCert
    main.cpp
    resources/Icons.qrc
)

qt_add_qml_module(SignCert
    URI SignCertQml
    VERSION 1.0

    QML_FILES
        Main.qml
        qmls/Divider.qml
        qmls/Status.qml
        qmls/PersistentFileDialog.qml
        qmls/PersistentFolderDialog.qml
        qmls/PasswordModal.qml

    SOURCES
        include/controller.hpp
        include/csrsigner.hpp
        include/filehandler.hpp
        include/types.hpp
        src/controller.cpp
        src/csrsigner.cpp
)

target_include_directories(SignCert
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(SignCert
    PRIVATE botan::botan Qt6::Quick
)

include(GNUInstallDirs)

install(TARGETS SignCert
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

qt_generate_deploy_qml_app_script(
    TARGET SignCert
    OUTPUT_SCRIPT deploy_script
)

install(SCRIPT ${deploy_script})
