PHP_ARG_ENABLE([unibreak],
  [whether to enable unibreak support],
  [AS_HELP_STRING([--enable-unibreak], [Enable the libunibreak bindings])],
  [no])

PHP_ARG_ENABLE([unibreak-probes],
  [whether to build the unibreak probe switch],
  [AS_HELP_STRING([--enable-unibreak-probes],
    [Build the PHPUB_PROBE_OFF switch that tests/Probes drives: env PHPUB_PROBE_OFF=<site id> turns that kept refusal off. Never for a release build])],
  [no],
  [no])

if test "$PHP_UNIBREAK" != "no"; then
  if test "$PHP_UNIBREAK_PROBES" != "no"; then
    AC_DEFINE([PHPUB_PROBES], [1], [Kept refusal sites can be turned off through env PHPUB_PROBE_OFF])
  fi

  dnl libunibreak 5.1 is the floor.
  PKG_CHECK_MODULES([UNIBREAK], [libunibreak >= 5.1])
  PHP_EVAL_INCLINE([$UNIBREAK_CFLAGS])
  PHP_EVAL_LIBLINE([$UNIBREAK_LIBS], [UNIBREAK_SHARED_LIBADD])
  PHP_SUBST([UNIBREAK_SHARED_LIBADD])

  PHP_NEW_EXTENSION([unibreak],
    [src/unibreak.c src/runtime.c src/unibreakdef.c src/linebreak.c src/wordbreak.c src/graphemebreak.c],
    [$ext_shared],, [-DZEND_ENABLE_STATIC_TSRMLS_CACHE=1 -Wall -Wextra])
  PHP_ADD_BUILD_DIR([$ext_builddir/src])
fi
