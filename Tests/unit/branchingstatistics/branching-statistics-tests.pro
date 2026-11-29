# Unit tests of the learned branching statistics of the disjuncts (CDisjunctBranchingStatistics): the smoothed
# learned priority offset, the counter-independent position offset and the atomic counters. They are built as an
# executable of their own, so that the production binary carries nothing of them:
# `cd Tests/unit/branchingstatistics && qmake branching-statistics-tests.pro && make` produces
# Release/KoncludeBranchingStatisticsTests, which exits with 0 when all checks pass and with 1 otherwise.

TEMPLATE = app
TARGET = KoncludeBranchingStatisticsTests
DESTDIR = ./Release

QT += core
QT -= gui

CONFIG += console release warn_off c++11 thread
CONFIG -= app_bundle

INCLUDEPATH += ../../../Source

DEFINES += KONCLUDE_FORCE_ALL_DEBUG_DEACTIVATED

SOURCES += \
    main.cpp \
    ../../../Source/Reasoner/Ontology/CBranchingStatistics.cpp \
    ../../../Source/Reasoner/Ontology/CDisjunctBranchingStatistics.cpp

HEADERS += \
    ../../../Source/Reasoner/Ontology/CBranchingStatistics.h \
    ../../../Source/Reasoner/Ontology/CDisjunctBranchingStatistics.h

OBJECTS_DIR += ./release
MOC_DIR += ./release
