#! /usr/bin/env tcsh 
if (! $?NODEBUG) then
    set ROOT_BUILD="Debug"
else
    set ROOT_BUILD="Release"
endif
echo "ROOT_BUILD = $ROOT_BUILD"
# -Dafs=ON 
#cmake cmake ${ROOT}/${ROOT_LEVEL}/root -DCMAKE_INSTALL_PREFIX=${ROOTSYS} -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER=/usr/bin/clang -DCMAKE_CXX_COMPILER=/usr/bin/clang++ -DCMAKE_LINKER=clang++ -Dall=ON -Dcxx11=ON -Dlibcxx=ON -Dcacoa=ON -Dgdml=ON -Dgsl_shared=ON -Dminuit2=ON -Dqt=ON -Drootfit=ON -Dtable=ON -Dvc=ON 
#cmake cmake ${ROOT}/${ROOT_LEVEL}/root -DCMAKE_INSTALL_PREFIX=${ROOTSYS} -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ -DCMAKE_LINKER=g++ -Dall=ON -Dcxx11=ON -Dlibcxx=ON -Dcacoa=ON -Dgdml=ON -Dgsl_shared=ON -Dminuit2=ON -Dqt=ON -Drootfit=ON -Dtable=ON -Dvc=ON 
#setenv GSL_ROOT_DIR ${XOPTSTAR}
#setenv PYTHIA6_LIBRARY ${STAR_LIB}
#setenv PYTHIA6         ${XOPTSTAR}/lib
#setenv PYTHIA6_LIBRARY ${XOPTSTAR}/lib
##setenv PYTHIA6_INCLUDE_DIR ${XOPTSTAR}/include
#setenv PYTHIA6_INCLUDE_DIR ${STAR}/.${STAR_HOST_SYS}/include
#setenv PYTHIA8_LIBRARY ${XOPTSTAR}/lib
#setenv PYTHIA8_INCLUDE_DIR ${XOPTSTAR}}/include
#setenv PYTHIA6_LIBRARIS ${XOPTSTAR}/lib/libPythia6.so
#setenv PYTHIA6_DIR ${XOPTSTAR}
#setenv PYTHIA8_DIR ${XOPTSTAR}
setenv CC `which gcc`
setenv CXX `which g++`
setenv FC `which gfortran`
echo "FC = $FC"
setenv QT_LIBRARY_DIR ${QTDIR}/lib
setenv QT_INCLUDE_DIR ${QTDIR}/include
setenv QT_MOC_EXECUTABLE ${QTDIR}/bin/moc
setenv Qt4 ${QTDIR}
switch ( $STAR_HOST_SYS )  
    case *gcc6*: # does not work with ROOT >+ 6.30.00
    setenv EXTRA_OFF " -Dtbb=OFF"
    setenv CMAKE_CXX_FLAGS "-std=c++17 -fdiagnostics-color=always"# -msse4.2"
    setenv CMAKE_C_FLAGS "-fdiagnostics-color=always -msse4.2"
    breaksw
    default:
#     exit 1
    setenv EXTRA_OFF ""
    setenv CMAKE_CXX_FLAGS " -fdiagnostics-color=always"# -msse4.2"
    setenv CMAKE_C_FLAGS " -fdiagnostics-color=always"# -msse4.2"
 endsw  
# Find and then delete all files under current directory (.) that:
#  1. contains "cmake" (case-&insensitive) in its path (wholename)
#  2. name is not CMakeLists.txt
find . -iwholename '*cmake*' -not -name CMakeLists.txt -delete
rm -f CMakeCache.txt
#cmake cmake ${ROOT}/${ROOT_LEVEL}/root -DCMAKE_INSTALL_PREFIX=${ROOTSYS} -DCMAKE_BUILD_TYPE=Debug -Dall=ON -Dcxx11=ON -Dlibcxx=ON -Dcacoa=ON -Dgdml=ON -Dgsl_shared=ON -Dminuit2=ON -Dqt=ON -Drootfit=ON -Dtable=ON -Dvc=ON 
#cmake ${ROOT}/${ROOT_LEVEL}/root -DCMAKE_INSTALL_PREFIX=${ROOTSYS} -DCMAKE_BUILD_TYPE="${ROOT_BUILD}" -Wno-dev \
# -DCMAKE_C_COMPILER="${CC}" -DCMAKE_CXX_COMPILER="${CXX}" -DCMAKE_Fortran_COMPILER="${FC}" -Dfortran=ON \
# -Dall=ON \
# -Dlibcxx=ON -Dcacoa=ON -Dgdml=ON -Dminuit2=ON -Dqt=OFF -Drootfit=ON -Dvc=OFF -Dunuran=oFF \
# -Dpyroot=ON \
# -Dpythia6=ON  -Dpythia8=ON \
# -Dbuiltin_vdt=ON \
# -Dtbb=OFF \
# -Dvecgeom=OFF  \
# -DXROOTD_ROOT_DIR="${XOPTSTAR}" \
# -DCMAKE_CXX_FLAGS="-fdiagnostics-color=always -msse4.2" \
# -DCMAKE_C_FLAGS="-fdiagnostics-color=always -msse4.2" \
# -Dtable=ON \
# -Dvmc=ON \
# -Dimt=OFF \
# -Druntime_cxxmodules=ON \
# -Dbuiltin_gtest=OFF \
# -Dr=OFF \
# -Dcude=OFF 
# -Dgsl_shared=ON   since 6.30.00
# -Dbuiltin_afterimage=ON \
# -Dpyroot=ON \
# -Droot7=OFF \  for 6.23.01
#-Dcxx11=ON 
#-DCMAKE_CXX_STANDARD
# problems with tbb => -Dimt=OFF 
#-Dtbb=OFF  \
#-D builtin_tbb=OFF \
# -Dbuiltin_cfitsio=On 
#  -Dbuiltin_xrootd=ON 
#-DPYTHIA6_DIR=${XOPTSTAR} \
#-DPYTHIA8_DIR=${XOPTSTAR} \
#-DPYTHIA8_INCLUDE_DIR=${XOPTSTAR}}/include \
#-Dbuiltin_cfitsio=On -DCMAKE_CXX_FLAGS="-fdiagnostics-color=always -msse -msse2 -msse3 -msse4.1 -mssse3" \
#-DCMAKE_C_FLAGS="-fdiagnostics-color=always -msse -msse2 -msse3 -msse4.1 -mssse3" \
# cmake --build . -- install -j8
#if ($?CMAKE_PREFIX_PATH) then 
#  setenv EXTRA_OFF "${EXTRA_OFF}  -DCMAKE_PREFIX_PATH=${XOPTSTAR}/spack"; # -DZSTD_INCLUDE_DIR=${XOPTSTAR}/spack/include -DZSTD_LIBRARIES=${XOPTSTAR}/spack/lib -DMYSQL_CONFIG_EXECUTABLE=${XOPTSTAR}/spack/bin"
##  echo "EXTRA_OFF = ${EXTRA_OFF}, CMAKE_CXX_FLAGS = ${CMAKE_CXX_FLAGS}, CMAKE_C_FLAGS = ${CMAKE_C_FLAGS}"
#endif
#setenv DAVIX_INCLUDE_DIRS ${XOPTSTAR}/spack/include
#setenv DAVIX_INCLUDE_DIRS ${XOPTSTAR}/spack/include
if ($?CMAKE_INCLUDE_PATH) unsetenv CMAKE_INCLUDE_PATH
echo "EXTRA_OFF = ${EXTRA_OFF}"
cmake ${ROOT}/${ROOT_LEVEL}/root -DCMAKE_INSTALL_PREFIX=${ROOTSYS} -DCMAKE_BUILD_TYPE="${ROOT_BUILD}" \
-DCMAKE_C_COMPILER="${CC}" -DCMAKE_CXX_COMPILER="${CXX}" -DCMAKE_Fortran_COMPILER="${FC}" -Dfortran=ON \
-DPYTHIA6_DIR=${XOPTSTAR}/spack  -Dpythia6=ON \
-DPYTHIA8_DIR=${XOPTSTAR}/spack  -Dpythia8=ON \
-DCMAKE_CXX_FLAGS="${CMAKE_CXX_FLAGS}" -DCMAKE_C_FLAGS="${CMAKE_C_FLAGS}" \
-Dmathmore=ON \
-Dtable=ON \
-Dvmc=ON \
-DXROOTD_ROOT_DIR="${XOPTSTAR}/spack" \
-Droot7=ON \
-Ddavix=OFF \
-Dbuiltin_xxhash=ON \
-Dbuiltin_gl2ps=ON \
-Dbuiltin_ftgl=ON \
-Dbuiltin_llvm=ON \
-Dbuiltin_civetweb=ON \
-Dbuiltin_vdt=ON \
-Dbuiltin_cfitsio=ON \
-Dbuiltin_tbb=ON \
-Dbuiltin_openui5=ON \
-Dbuiltin_mathjax=ON \
-Dbuiltin_jsroot=ON \
${EXTRA_OFF}
#-DCMAKE_VERBOSE_MAKEFILE=ON \
#cmake --build . -- install -j8
# root 6.40.00 disable clang and clang++ from spack !!!
#-Dbuiltin_xrootd=ON \
#-DXROOTD_ROOT_DIR="${XOPTSTAR}" \
#-Dbuiltin_xrootd=ON \
# -Droofit=OFF \
