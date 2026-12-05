#include "runtime.h"

bool phpub_text(zend_string *s, zend_long len, size_t unit, uint32_t arg_num)
{
	/* libunibreak reads len code units from s without a bound of its own. */
	if (!PHPUB_PROBE_OFF("unibreak-text-length") && (len < 0 || (zend_ulong) len > ZSTR_LEN(s) / unit)) {
		zend_argument_value_error(arg_num + 1, "must be between 0 and the number of %zu-byte code units in argument #%u ($s)", unit, arg_num);
		return false;
	}
	return true;
}

bool phpub_index(zval *ip, zend_long len, uint32_t arg_num, size_t *index)
{
	zval *value = Z_REFVAL_P(ip);
	zend_long i;

	if (!zend_parse_arg_long(value, &i, NULL, false, arg_num)) {
		zend_wrong_parameter_type_error(arg_num, Z_EXPECTED_LONG, value);
		return false;
	}
	/* ub_get_next_char_* assert *ip <= len, and read s[*ip] where the assert is compiled out. */
	if (!PHPUB_PROBE_OFF("unibreak-next-index") && (i < 0 || i > len)) {
		zend_argument_value_error(arg_num, "must be between 0 and argument #2 ($len)");
		return false;
	}
	*index = (size_t) i;
	return true;
}

#ifdef PHPUB_PROBES
bool phpub_probe_off(const char *id)
{
	const char *off = getenv("PHPUB_PROBE_OFF");

	return off != NULL && strcmp(off, id) == 0;
}
#endif
