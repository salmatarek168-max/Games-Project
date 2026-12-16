include("/Users/ahmeda.baky/Games-Prpject/ASS3/build/Qt_6_12_1_for_macOS_Debug/.qt/QtDeploySupport.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/Ass3-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase")

qt6_deploy_runtime_dependencies(
    EXECUTABLE "Ass3.app"
)
