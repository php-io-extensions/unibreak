#ifndef PHP_UNIBREAK_H
#define PHP_UNIBREAK_H

extern zend_module_entry unibreak_module_entry;
#define phpext_unibreak_ptr &unibreak_module_entry

#define PHP_UNIBREAK_VERSION "0.11.0"

#if defined(ZTS) && defined(COMPILE_DL_UNIBREAK)
ZEND_TSRMLS_CACHE_EXTERN()
#endif

#endif
