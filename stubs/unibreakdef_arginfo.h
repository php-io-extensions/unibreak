/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: a0ab30604aa7e0a06aa4033c446b4a481e4365fa */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_ub_get_next_char_utf8, 0, 3, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, len, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(1, ip, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_ub_get_next_char_utf16 arginfo_ub_get_next_char_utf8

#define arginfo_ub_get_next_char_utf32 arginfo_ub_get_next_char_utf8

ZEND_FUNCTION(ub_get_next_char_utf8);
ZEND_FUNCTION(ub_get_next_char_utf16);
ZEND_FUNCTION(ub_get_next_char_utf32);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(ub_get_next_char_utf8, arginfo_ub_get_next_char_utf8)
	ZEND_FE(ub_get_next_char_utf16, arginfo_ub_get_next_char_utf16)
	ZEND_FE(ub_get_next_char_utf32, arginfo_ub_get_next_char_utf32)
	ZEND_FE_END
};

static void register_unibreakdef_symbols(int module_number)
{
	REGISTER_LONG_CONSTANT("EOS", EOS, CONST_PERSISTENT);
}
