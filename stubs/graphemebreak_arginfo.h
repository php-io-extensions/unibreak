/* This is a generated file, edit the .stub.php file instead.
 * Stub hash: 75fa3d848ac0a9b2111913c5af5a652d68e88e6c */

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_init_graphemebreak, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_set_graphemebreaks_utf8, 0, 4, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, s, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, len, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, lang, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, brks, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_set_graphemebreaks_utf16 arginfo_set_graphemebreaks_utf8

#define arginfo_set_graphemebreaks_utf32 arginfo_set_graphemebreaks_utf8

ZEND_FUNCTION(init_graphemebreak);
ZEND_FUNCTION(set_graphemebreaks_utf8);
ZEND_FUNCTION(set_graphemebreaks_utf16);
ZEND_FUNCTION(set_graphemebreaks_utf32);

static const zend_function_entry ext_functions[] = {
	ZEND_FE(init_graphemebreak, arginfo_init_graphemebreak)
	ZEND_FE(set_graphemebreaks_utf8, arginfo_set_graphemebreaks_utf8)
	ZEND_FE(set_graphemebreaks_utf16, arginfo_set_graphemebreaks_utf16)
	ZEND_FE(set_graphemebreaks_utf32, arginfo_set_graphemebreaks_utf32)
	ZEND_FE_END
};

static void register_graphemebreak_symbols(int module_number)
{
	REGISTER_LONG_CONSTANT("GRAPHEMEBREAK_BREAK", GRAPHEMEBREAK_BREAK, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GRAPHEMEBREAK_NOBREAK", GRAPHEMEBREAK_NOBREAK, CONST_PERSISTENT);
	REGISTER_LONG_CONSTANT("GRAPHEMEBREAK_INSIDEACHAR", GRAPHEMEBREAK_INSIDEACHAR, CONST_PERSISTENT);
}
