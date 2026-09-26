/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asadik <asadik@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/11 13:08:32 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/26 13:53:57 by asadik           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft/libft.h"
# include "ms_parsing.h"
# include <complex.h>
# include <fcntl.h>
# include <readline/readline.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/ioctl.h>
# include <unistd.h>
# include <signal.h>
# include <readline/history.h>
# include <dirent.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>

extern volatile sig_atomic_t	g_signal_global_variable;

typedef struct s_fds
{
	int		std_in;
	int		std_out;
}			t_fds;

typedef struct s_bc
{
	t_data	*data;
	t_env	**env;
}			t_bc;

typedef struct s_hd
{
	char		*name;
	int			fd;
	char		*eof;
	int			read;
	struct s_hd	*next;
}			t_hd;

typedef struct s_fr_c
{
	char	**args;
	int		*fds;
	t_hd	*hd;
}			t_fr_c;

t_data		*tokenizer_main(char *input, char **env);
char		**make_args_export(t_data *data);
int			output_main(t_data *data, t_env **env, t_hd *heredoc);
int			builtin(t_bc bc, char **args, int child, t_hd *hd);
int			prep_redir(t_bc bc, int *static_var, t_hd *hd);
void		freelist(t_data **list);
void		signals_and_such(void);
void		free_array(char **env);
int			ft_strcmp(const char *s1, const char *s2);
void		freeenv(t_env **list);
void		signalhandler(int sig_int);

char		*get_value(char *arg);

void		reset_free_list(t_data *data);
char		*set_variables(char **argv);
int			wordcount(const char *s, char c);
void		close_hd(t_hd *heredoc);
t_env		*default_env(void);

//single_run_utils
int			single_run_main_loop(t_bc bc, int *static_var, t_fr_c fr, int *fds);

//bc utils
t_bc		make_bc(t_data *data, t_env **env);
t_fr_c		make_fr(char **args, int *fds, t_hd *hd);

//main helpers
t_env		*create_env_list(char **envp);
char		*loop_message(t_env *env);
char		**list_to_arr(t_env *env);
char		*status_expand(char *str, int status);
void		reset_ignore(t_env *env);
int			is_in_squotes(char *s, int start, int end);
int			is_in_quotes(char *s, int start, int end);

//signals
int			signal_exec_handler(void);

// heredoc
t_hd		*initiate_heredoc(t_data *r, t_env *env);
t_data		*get_next_del(t_data *data);
t_data		*fetch_last_heredoc(t_data *data);
int			stall_and_open(t_hd **hds, int squotes, t_data *data, char **envp);
int			stall_heredoc(t_hd *hds, int squotes, char **envp);
t_hd		*create_heredocs(t_data *data, int squotes, char **envp);
t_hd		*last_del(t_hd *hds);
void		destroy_hds(t_hd **hds);
t_hd		*create_empty_hd(void);
void		open_hds(t_hd *hds);
void		close_and_destroy(t_hd **hd);
void		close_fds(t_hd *hds);
void		free_hds_args(t_hd *hds);
t_hd		*next_hd(t_hd *hd, t_data *data);

// check_rd
int			check_rd(t_data *data, char m);
void		check_rd_exit(t_data *data, char m);

// single_run
void		single_run(t_data *data, t_env **env, int *static_var, t_hd *hd);
void		single_run_b(t_bc bc, int *static_var, t_hd *hd);
void		single_run_c(t_bc bc, int *static_var, t_hd *hd, int *fds);

// final_run
int			final_run(t_bc bc, char **args, int *fds, t_hd *hd);

// piping_utils
void		make_pipes_c(t_bc bc, char **args, int *fds, t_hd *hd);
void		make_pipes_b(t_bc bc, char **args, t_hd *hd);
int			find_pipe(t_data *data);

// making args/env
char		**make_env_array(t_env *env);
char		**make_args(t_data *data);

// cmd
void		cmd(char *cmd, char **args, t_env *env, t_bc bc);

// output_main utils
void		find_next_cmd(t_data **data);
int			is_command(t_bc bc, int *in_out, t_hd *hd, char **args);
void		del_ignores(t_env **env);

// builtin_utils.c
char		*get_value(char *arg);
char		*get_name(char *arg);
int			ft_strcmp(const char *s1, const char *s2);
t_env		*fetch(char *name, t_env *env);

// export
int			ft_export(char **arg, t_env **env);
void		ft_export_no_args(t_env *env);
int			is_valid_identifier(char *s);
int			islegalenvname(char *s);
int			find_equals(char *arg);

// env
int			ft_env(t_env *env, char **args);

// pwd
int			ft_pwd(void);

// unset
int			ft_unset(t_env **env, char **args);
void		main_loop_unset(t_env **env, char *arg);

// echo
int			ft_echo(t_data *args);

// exit
int			valid_exit(char **args, int status, int *exitcode);
void		actual_exit(t_env *env, int *exitcode, int child);

// cd
int			ft_cd(char **arg, t_env *env);
char		*custom_get_value(char *str);

//heredoc expansion
char		*stitch(char *fh, char *num, char *sh);

#endif
