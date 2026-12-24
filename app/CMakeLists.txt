add_executable(uin-campus main.cpp)
target_link_libraries(uin-campus PRIVATE uin::core uincampus_options)
install(TARGETS uin-campus RUNTIME DESTINATION bin)

add_executable(uin-campus-statistiques tp3_statistiques.cpp)
target_link_libraries(uin-campus-statistiques PRIVATE uin::core uincampus_options)

add_executable(uin-campus-carnet carnet_notes.cpp)
target_link_libraries(uin-campus-carnet PRIVATE uin::core uincampus_options)

add_executable(uin-campus-tp5 tp5_tableau_dynamique.cpp)
target_link_libraries(uin-campus-tp5 PRIVATE uincampus_options)

add_executable(uin-campus-tp7 tp7_carte.cpp)
target_link_libraries(uin-campus-tp7 PRIVATE uin::core uincampus_options)

add_executable(uin-campus-tp8 tp8_cycle_vie.cpp)
target_link_libraries(uin-campus-tp8 PRIVATE uincampus_options)

add_executable(uin-campus-tp9 tp9_copie_deplacement.cpp)
target_link_libraries(uin-campus-tp9 PRIVATE uin::core uincampus_options)

add_executable(uin-campus-tp10 tp10_planning.cpp ../tp10/examen.cpp)
target_link_libraries(uin-campus-tp10 PRIVATE uincampus_options)

add_executable(uin-campus-tp10-verifications tp10_verifications.cpp ../tp10/examen.cpp)
target_link_libraries(uin-campus-tp10-verifications PRIVATE uin::core uincampus_options)

add_executable(uin-campus-tp11 tp11_matrice.cpp ../tp11/matrice.cpp)
target_link_libraries(uin-campus-tp11 PRIVATE uin::core uincampus_options)

add_executable(uin-campus-tp12 tp12_heritage.cpp)
target_link_libraries(uin-campus-tp12 PRIVATE uincampus_options)

add_executable(uin-campus-tp12-verifications tp12_verifications.cpp)
target_link_libraries(uin-campus-tp12-verifications PRIVATE uin::core uincampus_options)

add_executable(uin-campus-tp13 tp13_notifications.cpp ../tp13/notificateur.cpp)
target_link_libraries(uin-campus-tp13 PRIVATE uincampus_options)

add_executable(uin-campus-tp13-verifications tp13_verifications.cpp ../tp13/notificateur.cpp)
target_link_libraries(uin-campus-tp13-verifications PRIVATE uin::core uincampus_options)
