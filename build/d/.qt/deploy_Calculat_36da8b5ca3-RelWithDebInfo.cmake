include("D:/Qt Project/Calculat/build/d/.qt/QtDeploySupport-RelWithDebInfo.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/Calculat-plugins-RelWithDebInfo.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase")

qt6_deploy_runtime_dependencies(
    EXECUTABLE "D:/Qt Project/Calculat/build/d/RelWithDebInfo/Calculat.exe"
    GENERATE_QT_CONF
)
