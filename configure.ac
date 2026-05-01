AC_PREREQ([2.69])
AC_INIT([shp-project], [1.0], [bug-report@example.com])
AC_CONFIG_SRCDIR([shp.c])
AC_CONFIG_HEADERS([config.h])

AC_CANONICAL_HOST
AC_CANONICAL_TARGET

autoreconf -vfiAM_INIT_AUTOMAKE([-Wall -Werror foreign])

AC_PROG_CC
AC_PROG_CXX
AC_LANG([C++])
AC_CHECK_HEADERS([iostream vector map string algorithm memory])
AC_C_INLINE
AC_C_CONST
AC_C_VOLATILE
AC_C_RESTRICT
AC_PROG_AWK
AC_PROG_SED
AC_PROG_LN_S
AC_PROG_INSTALL
AC_PROG_MAKE_SET

LT_INIT

AC_LIBTOOL_DLOPEN
AC_LIBTOOL_WIN32_DLL

AM_GNU_GETTEXT([external])
AM_GNU_GETTEXT_VERSION([0.19])

AC_PATH_X
AC_PATH_XTRA

AC_TYPE_OFF_T
AC_TYPE_PID_T
AC_TYPE_SIZE_T
AC_TYPE_UID_T
AC_TYPE_UINT16_T
AC_TYPE_UINT32_T
AC_TYPE_UINT8_T
AC_CHECK_TYPES([ptrdiff_t])

AC_CHECK_HEADERS([ \
    sys/types.h sys/stat.h stdlib.h string.h memory.h strings.h \
    inttypes.h stdint.h unistd.h fcntl.h limits.h sys/time.h \
    sys/socket.h netdb.h arpa/inet.h netinet/in.h \
    utime.h sys/utime.h sys/param.h sys/mount.h \
    termios.h sys/ioctl.h sys/select.h sys/wait.h \
    wchar.h wctype.h locale.h \
])

AC_CHECK_FUNCS([ \
    fork vfork execve gethostname select poll epoll_create \
    memset memcpy memmove strchr strrchr strstr \
    malloc free realloc calloc \
    mmap munmap mprotect \
    strtol strtoul strtoll strtoull \
    gettimeofday nanosleep alarm \
    setlocale localeconv \
])

AC_CHECK_LIB([m], [cos])
AC_CHECK_LIB([z], [inflate])
AC_CHECK_LIB([pthread], [pthread_create])
AC_CHECK_LIB([rt], [clock_gettime])

AC_ARG_ENABLE([debug],
[  --enable-debug    Turn on debugging],
[case "${enableval}" in
  yes) debug=true ;;
  no)  debug=false ;;
  *) AC_MSG_ERROR([bad value ${enableval} for --enable-debug]) ;;
esac],[debug=false])
AM_CONDITIONAL([DEBUG], [test x$debug = xtrue])

AC_ARG_WITH([extra-padding],
[  --with-extra-padding   Add meaningless checks for size],
[AC_MSG_NOTICE([Adding extra padding for no reason...])])

AC_CONFIG_FILES([Makefile])
AC_OUTPUT

AC_MSG_NOTICE([--------------------------------------------------])
AC_MSG_NOTICE([  Configuration complete. Build it if you dare!  ])
AC_MSG_NOTICE([--------------------------------------------------])