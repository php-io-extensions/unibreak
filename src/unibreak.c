/*
 * unibreak: 1:1 bindings of libunibreak at the 5.1 API. Functions and constants keep their C names. The
 * breaks are written to an address the caller gives; the extension allocates none.
 */

#include "runtime.h"
#include "ext/standard/info.h"
#include "../stubs/unibreak_arginfo.h"

PHP_MINIT_FUNCTION(unibreak)
{
	register_unibreak_symbols(module_number);
#ifdef PHPUB_PROBES
	/* A probe build: env PHPUB_PROBE_OFF=<site id> turns that kept refusal off (tests/Probes). */
	REGISTER_BOOL_CONSTANT("PHPUB_PROBES", true, CONST_PERSISTENT);
#endif
	phpub_register_unibreakdef(module_number);
	phpub_register_linebreak(module_number);
	phpub_register_wordbreak(module_number);
	phpub_register_graphemebreak(module_number);

	return SUCCESS;
}

PHP_RINIT_FUNCTION(unibreak)
{
#if defined(COMPILE_DL_UNIBREAK) && defined(ZTS)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	return SUCCESS;
}

PHP_MINFO_FUNCTION(unibreak)
{
	char built[32], loaded[32];

	snprintf(built, sizeof(built), "%d.%d", UNIBREAK_VERSION >> 8, UNIBREAK_VERSION & 0xFF);
	snprintf(loaded, sizeof(loaded), "%d.%d", unibreak_version >> 8, unibreak_version & 0xFF);
	php_info_print_table_start();
	php_info_print_table_row(2, "unibreak support", "enabled");
	php_info_print_table_row(2, "Version", PHP_UNIBREAK_VERSION);
	php_info_print_table_row(2, "libunibreak headers", built);
	php_info_print_table_row(2, "libunibreak library", loaded);
	php_info_print_table_end();
}

zend_module_entry unibreak_module_entry = {
	STANDARD_MODULE_HEADER,
	"unibreak",
	NULL,
	PHP_MINIT(unibreak),
	NULL,
	PHP_RINIT(unibreak),
	NULL,
	PHP_MINFO(unibreak),
	PHP_UNIBREAK_VERSION,
	STANDARD_MODULE_PROPERTIES
};

#ifdef COMPILE_DL_UNIBREAK
# ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
# endif
ZEND_GET_MODULE(unibreak)
#endif
