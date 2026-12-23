# SPDX-FileCopyrightText: 2020 Volker Krause <vkrause@kde.org>
# SPDX-FileCopyrightText: 2025 Carl Schwan <carl@carlschwan.eu>
# SPDX-License-Identifier: BSD-3-Clause

if(ANDROID)
    add_library(SolidExtras)
else()
    add_library(SolidExtras STATIC)
endif()

target_sources(SolidExtras PRIVATE
    brightnessmanager.cpp
)

ecm_add_qml_module(SolidExtras GENERATE_PLUGIN_SOURCE
    URI org.kde.solidextras
)

if (ANDROID)
    add_subdirectory(android)
    target_sources(SolidExtras PRIVATE
        androidbrightnessbackend.cpp
    )
elseif (TARGET Qt::DBus)
    qt_add_dbus_interface(SolidExtras_SRCS org.kde.Solid.PowerManagement.Actions.BrightnessControl.xml brightnesscontroldbusinterface)
    target_sources(SolidExtras PRIVATE
        solidbrightnessbackend.cpp
        ${SolidExtras_SRCS}
    )
    target_link_libraries(SolidExtras PRIVATE Qt::DBus)
endif()

target_link_libraries(SolidExtras PUBLIC Qt::Core)

if (ANDROID)
    install(TARGETS SolidExtras ${KF_INSTALL_TARGETS_DEFAULT_ARGS})
endif()
