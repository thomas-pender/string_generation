AC_PREREQ([2.71])
AC_INIT([combinat], [0.0])

AC_CONFIG_MACRO_DIR([m4])
AC_CONFIG_AUX_DIR([build-aux])
AC_CONFIG_SRCDIR([src/boolean_matrix.cpp])
AC_CONFIG_HEADERS([src/config.h])

AM_INIT_AUTOMAKE([subdir-objects -Wall -Werror])

AM_PROG_AR

LT_PREREQ([2.4.6])
LT_INIT([static disable-shared])

dnl : ${CXXFLAGS="-O3"}
: ${CXXFLAGS="-O0 -g"}
AC_PROG_CXX

#-------------------------------------------------
# C++20
#-------------------------------------------------
AX_CXX_COMPILE_STDCXX(20)
#-------------------------------------------------

#-------------------------------------------------
# GNU C++
#-------------------------------------------------
AC_PROG_CXX
if test x${GXX} = xyes; then
AC_DEFINE([HAVE_GXX], [1], [GNU C++ enabled])
fi
#-------------------------------------------------

#-------------------------------------------------
# asynchronous execution
#-------------------------------------------------
AC_ARG_ENABLE([async-exec],
[AS_HELP_STRING([--disable-async-exec],
[disable asynchronous execution @<:@default: enabled@:>@])],
[async_exec=${enableval}], [async_exec=yes])

if test "x${async_exec}" = xyes; then
AX_PTHREAD
CXX=$PTHREAD_CXX
LIBS="$PTHREAD_LIBS $LIBS"
CXXFLAGS="$CXXFLAGS $PTHREAD_CXXFLAGS"
fi
#-------------------------------------------------

AC_CONFIG_FILES([Makefile])

AC_OUTPUT

cat << EOF

============================================================

${PACKAGE_NAME} version ${PACKAGE_VERSION}

Prefix: ${prefix}
CXX compiler: '${CXX} ${CXXFLAGS} ${CPPFLAGS} ${LDFLAGS} ${LIBS}'

Package features:
EOF

if test "x${async_exec}" = xyes; then
cat << EOF
    - Asyncronous execution... enabled.
EOF
else
cat << EOF
    - Asyncronous execution... disabled.
EOF
fi;

cat << EOF

Compile and install with 'make && sudo make install'.

============================================================

EOF
