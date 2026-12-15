#include "clic/error.h"

const char *clic_error_string(clic_error e)
{
	switch (e) {
		case CLIC_ERR_DUPLICATE:
			return "Duplicated option or command defition";
		case CLIC_ERR_INVALID_ARITY:
			return "Invalid arity";
		case CLIC_ERR_SHORT_INVALID_CHAR:
			return "Invalid char in option short name";
		case CLIC_ERR_SHORT_TOO_LONG:
			return "Option short name is too long";
		case CLIC_ERR_LONG_INVALID_CHAR:
			return "Invalid char in option long name";
		case CLIC_ERR_LONG_TOO_SHORT:
			return "Option long name is too short";
		case CLIC_ERR_NOT_FOUND:
			return "Option or command not found";
		case CLIC_ERR_NO_NAME:
			return "Option or command does not have long or short name";
		case CLIC_ERR_NULL_ARG:
			return "One or more nil arguments";
		case CLIC_ERR_INTERNAL:
			return "Internal unknown error";
		case CLIC_OK:
			return "No errors";
		default:
			return "INVALID ERROR CODE";
	}	
}
