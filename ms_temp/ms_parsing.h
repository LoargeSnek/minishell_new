/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_parsing.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anton <anton@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/25 12:59:35 by flaltens          #+#    #+#             */
/*   Updated: 2026/09/07 13:58:26 by anton            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MS_PARSING_H
# define MS_PARSING_H

enum	e_type
{
	CMD,
	BUILTIN,
	ARG,
	PIPE,
	RDIN,
	RDOUT,
	APPEND,
	HEREDOC
};

enum	e_quotes
{
	NOQUOTES,
	SQUOTES,
	DQUOTES
};

enum	e_expanded
{
	IS,
	ISNT
};

typedef struct s_data
{
	char			*str;
	char			*cmd_path;
	enum e_type		type;
	enum e_quotes	quotes;
	struct s_data	*next;
	struct s_data	*prev;
}		t_data;

//status_expand
char		*status_expand(char *input, int status);

//input check
int			input_check(char *input);
int			rd_check(char *input);
int			pipe_check(char *input);
int			quote_check(char *input);
void		skip_quotes(char *input, int *i, char q);
int			is_ws(char c);

//expansion
char		*expand(char *var, char **env);
char		*make_fh(int s, char *var);
char		*make_sh(int e, char *var);

//path
char		*search_in_path(char *str, char **env);
char		*search_path_entries(char *path, char *name);
char		*get_path(char **env);
char		*join_path(char *dir, int dir_len, char *name);

//t_data utility functions
void		t_data_add_back(t_data **head, t_data *create);
t_data		*t_data_new(char *str, enum e_quotes quotes,
				enum e_type token_type, char **env);

//tokenizer utils
int			is_operator(char c);
char		*append_part(char *word, char *part);
char		*parse_quoted_part(char *input, int *i,
				enum e_quotes *quotes, char **env);
char		*parse_plain_part(char *input, int *i, char **env);
char		*parse_word(char *input, int *i, enum e_quotes *quotes,
				char **env);
int			is_builtin(char *str);
int			is_operator(char c);
int			operator_len(char *input);
enum e_type	operator_type(char *input);

t_data		*make_test_data(char *input, char **env);

#endif
