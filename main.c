/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fscharf <fscharf@student.42vienna.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/11 13:04:13 by flaltens          #+#    #+#             */
/*   Updated: 2026/08/03 17:06:26 by fscharf          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	input_handler(char *input, t_env *env, int *status, char **tenv)
{
	t_data	*data;
	t_hd	*heredoc;

	data = tokenizer_main(input, tenv);
	if (data && data->str[0] == '\0' && data->next == NULL
		&& data->quotes == NOQUOTES)
	{
		free_array(tenv);
		free(input);
		*status = 0;
	}
	else
	{
		free_array(tenv);
		free(input);
		heredoc = initiate_heredoc(data, env);
		if (heredoc != NULL)
		{
			// signal(SIGINT, signal_exec_handler);
			*status = output_main(data, env, heredoc);
			close_and_destroy(&heredoc);
		}
	}
	freelist(&data);
	reset_ignore(env);
}

static void	main_if(int *status, char *input, t_env *env)
{
	char	**tenv;

	tenv = list_to_arr(env);
	input = status_expand(input, *status);
	if (input_check(input) == 1)
	{
		free_array(tenv);
		free(input);
		*status = 2;
	}
	else
		input_handler(input, env, status, tenv);
}

static char	*input_init(int *status, t_env *env)
{
	char	*input;
	int		ret;
	int		exitcode;
	char	*message;

	exitcode = 0;
	if (g_signal_global_variable == 1)
		*status = 130;
	g_signal_global_variable = 0;
	// signal(SIGINT, signalhandler);
	message = loop_message();
	if (!message)
		return (NULL);
	input = readline(message);
	free(message);
	if (input == NULL)
	{
		ret = valid_exit(NULL, *status, &exitcode);
		if (ret != 1)
			actual_exit(env, &exitcode, 0);
		else
			*status = ret;
	}
	return (input);
}

static char	*free_input(char *input)
{
	free(input);
	return (NULL);
}

int	main(int argc, char **argv, char **envp)
{
	char	*input;
	t_env	*env;
	int		status;

	status = 0;
	input = set_variables(argv);
	if (argc != 1)
		return (0);
	signals_and_such();
	env = create_env_list(envp);
	if (!env)
		return (1);
	while (1)
	{
		input = input_init(&status, env);
		if (!input)
			return (1);
		if (input[0] != '\0')
			add_history(input);
		if (input[0] == '\0')
			input = free_input(input);
		if (input != NULL)
			main_if(&status, input, env);
	}
	return (0);
}
