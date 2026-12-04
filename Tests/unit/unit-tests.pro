# Unit tests of the self-contained parts of Konclude. They are built as an executable of their own, so
# that the production binary carries nothing of them: `cd Tests/unit && qmake unit-tests.pro && make -j`
# produces Release/KoncludeUnitTests, which exits with 0 when all checks pass and with 1 otherwise.
#
# The first suite covers the memory management contract of the memory managed containers (issue #42).
# It needs nothing of the reasoner: the containers, their data classes, the allocation manager interface
# and a context implementation are enough. KONCLUDE_MEMORY_ALLOCATION_ACCOUNTING makes CMemoryAllocator
# count the allocations that fall back to malloc, i.e. the ones a container without a memory manager
# performs; the test uses that counter to prove that a container created with a context never takes that
# path. The define exists only here, so the counter costs nothing in the reasoner itself.
#
# The second suite covers the learned branching statistics of the disjuncts and disjunctions (the smoothed
# learned priority offset, the counter-independent position offset, the difficulty offset of the disjunction
# order, the reliability of the cached model bonus per task purpose, the atomic counters).
#
# main.cpp runs every suite; each suite is a function in its own directory that returns its failed checks.

TEMPLATE = app
TARGET = KoncludeUnitTests
DESTDIR = ./Release

QT += core
QT -= gui

CONFIG += console release warn_off c++11 thread
CONFIG -= app_bundle

INCLUDEPATH += ../../Source

DEFINES += KONCLUDE_FORCE_ALL_DEBUG_DEACTIVATED KONCLUDE_MEMORY_ALLOCATION_ACCOUNTING

SOURCES += \
    main.cpp \
    managedcontainer/ManagedContainerTests.cpp \
    branchingstatistics/BranchingStatisticsTests.cpp \
    ../../Source/Reasoner/Ontology/CBranchingStatistics.cpp \
    ../../Source/Reasoner/Ontology/CDisjunctBranchingStatistics.cpp \
    ../../Source/Reasoner/Ontology/CQualifyBranchingStatistics.cpp \
    ../../Source/Reasoner/Ontology/CDisjunctionBranchingStatistics.cpp \
    ../../Source/Context/CContext.cpp \
    ../../Source/Context/CContextBase.cpp \
    ../../Source/Utilities/Memory/CMemoryAllocationManager.cpp \
    ../../Source/Utilities/Memory/CMemoryAllocationException.cpp \
    $$files(../../Source/Utilities/Container/CQtManagedRestrictedModification*.cpp)

HEADERS += \
    ../../Source/Utilities/Memory/CMemoryAllocator.h \
    ../../Source/Utilities/Container/CQtManagedRestrictedModificationHash.h \
    ../../Source/Utilities/Container/CQtManagedRestrictedModificationSet.h \
    ../../Source/Utilities/Container/CQtManagedRestrictedModificationList.h \
    ../../Source/Utilities/Container/CQtManagedRestrictedModificationMap.h \
    ../../Source/Reasoner/Ontology/CBranchingStatistics.h \
    ../../Source/Reasoner/Ontology/CDisjunctBranchingStatistics.h \
    ../../Source/Reasoner/Ontology/CQualifyBranchingStatistics.h \
    ../../Source/Reasoner/Ontology/CDisjunctionBranchingStatistics.h

OBJECTS_DIR += ./release
MOC_DIR += ./release
