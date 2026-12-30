add_library(uincampus_bibliotheque
    src/Emprunt.cpp
    src/GestionnaireEmprunts.cpp
    src/Types.cpp
        ../../src/PersistanceBibliotheque.cpp
)

target_include_directories(uincampus_bibliotheque
    PUBLIC include
        PUBLIC ../../include
)

target_link_libraries(uincampus_bibliotheque
    PUBLIC uincampus_core
)

if(TARGET uincampus_options)
    target_link_libraries(uincampus_bibliotheque PRIVATE uincampus_options)
endif()

add_executable(uin-bibliotheque-verif
    tests/verif_emprunts.cpp
)

target_link_libraries(uin-bibliotheque-verif
    PRIVATE uincampus_bibliotheque
)
