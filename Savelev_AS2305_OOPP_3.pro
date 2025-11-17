QT += core gui widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

INCLUDEPATH += D:/5semestr/boost_1_89_0
LIBS += -L"D:/5semestr/boost_1_89_0/stage/lib" -llibboost_serialization-vc143-mt-gd-x64-1_89

SOURCES += \
    add_edit_dialog.cpp \
    bookshelf_widget.cpp \
    main.cpp \
    main_dialog.cpp \
    pch.cpp \
    savelev_book.cpp \
    savelev_bookshelf.cpp \
    mainwindow.cpp \
    savelev_textbook.cpp

HEADERS += \
    Utils.h \
    add_edit_dialog.h \
    bookshelf_widget.h \
    main_dialog.h \
    mainwindow.h \
    pch.h \
    savelev_book.h \
    savelev_bookshelf.h \
    savelev_textbook.h

FORMS += \
    add_edit_dialog.ui \
    main_dialog.ui \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
