cmake_minimum_required(VERSION 3.22)
project(FreeOffice VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Core Gui Svg Network)
find_package(OpenSSL REQUIRED)
if(NOT ANDROID)
    find_package(Qt6 QUIET COMPONENTS Pdf)
endif()

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBZIP REQUIRED IMPORTED_TARGET libzip)

set(SOURCES
    src/core/main.cpp
    src/core/Application.cpp
    src/core/Document.cpp
    src/core/DocumentManager.cpp
    src/writer/WriterDocument.cpp
    src/writer/WriterView.cpp
    src/calc/CalcDocument.cpp
    src/calc/CalcView.cpp
    src/impress/ImpressDocument.cpp
    src/impress/ImpressView.cpp
    src/io/FileFormat.cpp
    src/io/OdfFormat.cpp
    src/io/DocxFormat.cpp
    src/io/FormatRegistry.cpp
    src/ui/MainWindow.cpp
    src/ui/StartPage.cpp
    src/ui/Ribbon.cpp
    src/ui/NotificationPopup.cpp
    src/modules/ModuleDocument.cpp
    src/modules/CalendarView.cpp
    src/modules/NoteView.cpp
    src/modules/ServerView.cpp
    src/modules/FormsView.cpp
    src/modules/PlannerView.cpp
    src/modules/LoopView.cpp
    src/modules/ListsView.cpp
    src/mail/MailView.cpp
    src/security/PasswordManager.cpp
)

qt_add_executable(freeoffice MANUAL_FINALIZATION ${SOURCES})
target_include_directories(freeoffice PRIVATE src)
target_link_libraries(freeoffice PRIVATE
    Qt6::Widgets Qt6::Gui Qt6::Core Qt6::Svg Qt6::Network
    OpenSSL::Crypto
    PkgConfig::LIBZIP
)

if(NOT ANDROID AND Qt6Pdf_FOUND)
    target_link_libraries(freeoffice PRIVATE Qt6::Pdf)
endif()

qt_add_resources(freeoffice "app_resources"
    PREFIX "/"
    FILES icon.svg
)

if(NOT ANDROID)
    install(TARGETS freeoffice RUNTIME DESTINATION bin)
    install(FILES linux/freeoffice.desktop DESTINATION share/applications)
    install(FILES icon.svg DESTINATION share/icons/hicolor/scalable/apps RENAME freeoffice.svg)
endif()

if(ANDROID)
    set_property(TARGET freeoffice PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
        ${CMAKE_CURRENT_SOURCE_DIR}/android)
    set_property(TARGET freeoffice PROPERTY QT_ANDROID_TARGET_SDK_VERSION 34)
    set_property(TARGET freeoffice PROPERTY QT_ANDROID_MIN_SDK_VERSION 28)
    set_property(TARGET freeoffice PROPERTY QT_ANDROID_PACKAGE_NAME
        "org.freeoffice.app")
    set_property(TARGET freeoffice PROPERTY QT_ANDROID_VERSION_NAME "0.1.0")
    set_property(TARGET freeoffice PROPERTY QT_ANDROID_VERSION_CODE 1)
    qt_android_generate_deployment_settings(freeoffice)
endif()

qt_finalize_executable(freeoffice)