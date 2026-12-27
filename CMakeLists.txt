cmake_minimum_required(VERSION 3.16)

project(Game VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 项目使用了 Qt6 专有的多媒体 API（QAudioOutput 等），仅支持 Qt6
find_package(Qt6 REQUIRED COMPONENTS Core Widgets Multimedia)

set(PROJECT_SOURCES
    main.cpp
    mainscene.h mainscene.cpp mainscene.ui
    res.qrc

    myobj.h myobj.cpp
    animate.h animate.cpp
    coordinate.h coordinate.cpp
    soundmanager.h soundmanager.cpp

    # 场景与界面
    gamescene.h gamescene.cpp
    startwidget.h startwidget.cpp
    selectlevelwidget.h selectlevelwidget.cpp
    settingsmenu.h settingsmenu.cpp
    dialogbox.h dialogbox.cpp
    flagmeter.h flagmeter.cpp
    trophy.h trophy.cpp

    # 关卡与剧情
    gameleveldata.h gameleveldata.cpp
    dominator.h dominator.cpp
    varydominator.h varydominator.cpp

    # 商店 / 卡牌 / 道具
    shop.h shop.cpp
    sunlight.h sunlight.cpp
    card.h card.cpp
    cardscontainer.h cardscontainer.cpp
    selectplant.h selectplant.cpp
    shovel.h shovel.cpp
    mower.h mower.cpp
    plantarea.h plantarea.cpp

    # 植物
    plant.h plant.cpp
    peashooter.h peashooter.cpp
    snowpeashooter.h snowpeashooter.cpp
    sunflower.h sunflower.cpp
    wallnut.h wallnut.cpp
    cherrybomb.h cherrybomb.cpp
    potatomine.h potatomine.cpp
    scaredyshroom.h scaredyshroom.cpp
    chomper.h chomper.cpp
    repeater.h repeater.cpp
    puffshroom.h puffshroom.cpp
    sunshroom.h sunshroom.cpp
    fumeshroom.h fumeshroom.cpp
    iceshroom.h iceshroom.cpp
    doomshroom.h doomshroom.cpp
    squash.h squash.cpp
    threepeater.h threepeater.cpp
    jalapeno.h jalapeno.cpp
    torchwood.h torchwood.cpp
    spikeweed.h spikeweed.cpp
    tallnut.h tallnut.cpp
    starfruit.h starfruit.cpp
    splitpea.h splitpea.cpp
    garlic.h garlic.cpp
    twinsunflower.h twinsunflower.cpp
    gatlingpea.h gatlingpea.cpp
    spikerock.h spikerock.cpp
    gloomshroom.h gloomshroom.cpp
    hypnoshroom.h hypnoshroom.cpp
    lilypad.h lilypad.cpp
    tanglekelp.h tanglekelp.cpp
    seashroom.h seashroom.cpp
    bullet.h bullet.cpp
    snowpea.h snowpea.cpp

    # 僵尸
    zombie.h zombie.cpp
    nomalzombie.h nomalzombie.cpp
    screenzombie.h screenzombie.cpp
    conezombie.h conezombie.cpp
    bucketzombie.h bucketzombie.cpp
    footballzombie.h footballzombie.cpp
    duckytubezombie.h duckytubezombie.cpp
    snorkelzombie.h snorkelzombie.cpp
    dolphinriderzombie.h dolphinriderzombie.cpp
    zomboni.h zomboni.cpp
)

qt_add_executable(Game
    MANUAL_FINALIZATION
    ${PROJECT_SOURCES}
)

target_link_libraries(Game PRIVATE
    Qt6::Core
    Qt6::Widgets
    Qt6::Multimedia
)

set_target_properties(Game PROPERTIES
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS Game
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

qt_finalize_executable(Game)
