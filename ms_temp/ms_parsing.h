/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ms_parsing.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: flaltens <flaltens@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/25 12:59:35 by flaltens          #+#    #+#             */
/*   Updated: 2026/08/25 12:59:37 by flaltens         ###   ########.fr       */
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
char	*status_expand(char *input, int status);

//input check
int		input_check(char *input);
int		rd_check(char *input);
int		pipe_check(char *input);
int		quote_check(char *input);
void	skip_quotes(char *input, int *i, char q);
int		is_ws(char c);

//expansion
char	*expand(char *var, char **env);
char	*make_fh(int s, char *var);
char	*make_sh(int e, char *var);

t_data	*make_test_data(char *input, char **env);

#endif
