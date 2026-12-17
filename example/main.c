#include "clic.h"

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

void run_timer(unsigned int minutes, char *state)
{
	unsigned total_seconds = minutes * 60u;

	for(unsigned int remaining = total_seconds; remaining > 0; remaining--)
	{
		unsigned m = remaining /60;
		unsigned s = remaining % 60;
		
		printf("\r[%s] %02u:%02u ", state, m, s);
		fflush(stdout);
		sleep(1);
	}
	printf("\r[%s] 00:00 \n", state);
}

int invoke(root_command *root, void *user_data)
{
	(void)user_data;

	clic_error err;

	printf("Pomodoro inciado!\n");
	clic_opt *f_opt = clic_command_get_opt(root, "f");
	if(!f_opt) { fprintf(stderr, "option 'silent' nao encontrada\n"); return 1; }
	
	clic_opt *p_opt = clic_command_get_opt(root, "p");
	if(!p_opt) { fprintf(stderr, "option 'silent' nao encontrada\n"); return 1; }
	
	clic_opt *c_opt = clic_command_get_opt(root, "c");
	if(!c_opt) { fprintf(stderr, "option 'silent' nao encontrada\n"); return 1; }
	
	clic_opt *s_flag = clic_command_get_opt(root, "--silent");
	if(!s_flag) { fprintf(stderr, "option 'silent' nao encontrada\n"); return 1; }

	size_t f_argc = 0;
	size_t p_argc = 0;
	size_t c_argc = 0;

	unsigned int *f_value = clic_opt_get_args(f_opt, &f_argc, &err);
	if(err != CLIC_OK)
	{
		print_clic_error(err, __LINE__, __FILE__);
		return 1;
	}
	unsigned int *p_value = clic_opt_get_args(p_opt, &p_argc, &err);
	if(err != CLIC_OK)
	{
		print_clic_error(err, __LINE__, __FILE__);
		return 1;
	}
	
	unsigned int cycles = 1;
	if(clic_opt_was_provided(c_opt)) {
    	unsigned int *c = clic_opt_get_args(c_opt, &c_argc, &err);
    	if(c) {
			cycles = *c; 
			free(c); 
		}
	}

	bool isSilent = clic_opt_was_provided(s_flag);
	
	for(unsigned i = 0; i < cycles; i++)
	{
		printf("Novo ciclo\n");
		run_timer(*f_value, "Tempo de foco");
		if(!isSilent) system("notify-send 'Pomodoro' 'Hora de foco acabou!'");
		printf("Tempo de foco concluído!\n");

		run_timer(*p_value, "Tempo de descanso");
		if(!isSilent) system("notify-send 'Pomodoro 'Hora de descanso acabou!'");
		printf("Descanso concluído!\n");
	}

	printf("Pomodoro finalizado!");
	free(p_value);
	free(f_value);
	return 0;
}

int main(int argc, const char *argv[])
{
	clic_error err;
	root_command *root = NULL;
	err = clic_root_command_init(&root, "Gerenciar o tempo no pomodoro", invoke);
	if(err != CLIC_OK)
	{
		print_clic_error(err, __LINE__, __FILE__);
		return 1;
	}

	clic_opt *focus_opt;
	clic_opt *pause_opt;
	clic_opt *cycles_opt;
	clic_opt *silence_flag;

	err = clic_opt_new(&focus_opt, "-f", "--focus", "O tempo de foco", 1, CLIC_UINT, true);
	if(err != CLIC_OK)
	{
		print_clic_error(err,__LINE__,__FILE__);
		return 1;
	}

	clic_opt_new(&pause_opt, "p", "pause", "O tempo de pausa de cada ciclo", CLIC_ARITY_SINGLE, CLIC_UINT, true);
	if(err != CLIC_OK)
	{
		print_clic_error(err,__LINE__,__FILE__);
		return 1;
	}

	clic_opt_new(&cycles_opt, "c", "cycles", "Quantidade de ciclos do pomodoro", CLIC_ARITY_SINGLE, CLIC_UINT, false);
	if(err != CLIC_OK)
	{
		print_clic_error(err,__LINE__,__FILE__);
		return 1;
	}

	clic_opt_new(&silence_flag, NULL, "silent", "Silencia os avisos de passagem de ciclo", CLIC_ARITY_FLAG, CLIC_NULL, false);
	if(err != CLIC_OK)
	{
		print_clic_error(err,__LINE__,__FILE__);
		return 1;
	}
	
	if((err = clic_command_add_option(root, focus_opt)) != CLIC_OK)
	{	
		print_clic_error(err,__LINE__,__FILE__);
		return 1;
	}

	if((err = clic_command_add_option(root, pause_opt)) != CLIC_OK)
	{	
		print_clic_error(err,__LINE__,__FILE__);
		return 1;
	}

	if((err = clic_command_add_option(root, cycles_opt)) != CLIC_OK)
	{	
		print_clic_error(err,__LINE__,__FILE__);
		return 1;
	}

	if((err = clic_command_add_option(root, silence_flag)) != CLIC_OK)
	{	
		print_clic_error(err,__LINE__,__FILE__);
		return 1;
	}

	err = clic_parse(root, argc, argv);
	if(err != CLIC_OK)
	{
		print_clic_error(err, __LINE__, __FILE__);
		return 1;
	}

	int exit;
	err = clic_run(root, NULL, &exit);
	if(err != CLIC_OK)
	{
		print_clic_error(err, __LINE__, __FILE__);
		return 1;
	}
	clic_command_free_all(root);
	return exit;
}
