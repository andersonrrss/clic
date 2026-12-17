#include "clic/error.h"

#include <stdio.h>

void print_clic_error(clic_error e, int line, char *file)
{
	switch (e) {
		case CLIC_ERR_DUPLICATE:
			fprintf(stderr,"Duplicated option or command defition\n");
			break;
		case CLIC_ERR_SHORT_INVALID_CHAR:
			fprintf(stderr,"Invalid char in option short name\n");
			break;
		case CLIC_ERR_MISSING_REQUIRED:
			fprintf(stderr,"Missing required option\n");
			break;
		case CLIC_ERR_SHORT_TOO_LONG:
			fprintf(stderr,"Option short name is too long\n");
			break;
		case CLIC_ERR_LONG_INVALID_CHAR:
			fprintf(stderr,"Invalid char in option long name\n");
			break;
		case CLIC_ERR_INVALID_TYPE:
			fprintf(stderr,"Invalid type especified\n");
			break;
		case CLIC_ERR_NO_ACTION:
			fprintf(stderr,"Command has no action defined\n");
			break;
		case CLIC_ERR_LONG_TOO_SHORT:
			fprintf(stderr,"Option long name is too short\n");
			break;
		case CLIC_ERR_NOT_FOUND:
			fprintf(stderr,"Option or command not found\n");
			break;
		case CLIC_ERR_NO_NAME:
			fprintf(stderr,"Option or command does not have long or short name\n");
			break;
		case CLIC_ERR_NULL_ARG:
			fprintf(stderr,"One or more nil arguments\n");
			break;
		case CLIC_ERR_MISSING_ARGS:
			fprintf(stderr,"Option or command has missing arguments\n");
			break;
		case CLIC_ERR_TOO_MANY_ARGS:
			fprintf(stderr,"The current number of arguments exceeds the maximum number of arguments\n");
			break; 
		case CLIC_ERR_INTERNAL:
			fprintf(stderr,"Internal unknown error\n");
			break;
		case CLIC_OK:
			fprintf(stderr,"No errors\n");
			break;
		default:
			fprintf(stderr,"INVALID ERROR CODE\n");
	}
	fprintf(stderr,"error in line %i, at file %s\n", line, file);
}
