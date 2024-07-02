/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/05/27 23:36:06 by osarikay          #+#    #+#             */
/*   Updated: 2024/07/02 18:00:58 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft/libft.h"
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <readline/history.h>
# include <readline/readline.h>

#define HISTORY_FILE ".custom_history"
// # define PİPE '|'

typedef enum e_mode
{
	LINE_FREE,
	PROGRAM_FREE,
}					t_mode;

typedef enum e_token
{
	PIPE,
	CMD,
	NO_QUOTE,
	O_QUOTE,
	D_QUOTE,
	O_GREATER,
	D_GREATER,
	O_LESS,
	D_LESS,
	MY_SPACE,
	MY_NULL,
}					t_token;

typedef struct s_env
{
	char			*name;
	char			*value;
	struct s_env	*next;
}					t_env;

typedef struct s_cmd
{
	char			*str;
	unsigned int type; //! | > >> < cmd
	unsigned int	status;
	//! quote durumunu belirteceğiz. "" '' tırnaksız durumları

	struct s_cmd	*next;

}					t_cmd;
// ls -la src/
// execve(PATH, ARG, ENV);
// PATH /bin/ls
// char **ARG "ls" "-la" "src/" NULL 
typedef struct s_minishell
{
	t_env			*first_env;
	t_env			*last_env;
	t_cmd			*first_cmd;
	t_cmd			*last_cmd;
	// char			*cmd; //! kaldırılması muhtemel görünüyor.
	char			*line;

	int				start;
	int				end;

}					t_minishell;

# define MY_MINI_NAME "🚀🚀🚀 MINISHELL 🚀🚀🚀"

void				*s_malloc(t_minishell *mini, long count, size_t size);
void				ft_error(int error_num);
void				env_list(char **env, t_minishell *mini);
void				loop_free(char **str);
t_env				*ft_lstnew_env(void *name, void *value);
void				ft_lstadd_back_env(t_env **lst, t_env *new);
void				general_free(t_minishell *mini, t_mode free_type);
void				general_exit(t_minishell *mini, int error_num);
void				general_check(t_minishell *mini);

void				env_add(t_minishell *mini, char *name, char *value);

void				lexer(t_minishell *mini);
void				cmd_add(t_minishell *mini, t_token status, t_token type);
void				normalize_quotes(t_minishell *mini);

#endif