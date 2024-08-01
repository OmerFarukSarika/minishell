/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/14 11:35:50 by osarikay          #+#    #+#             */
/*   Updated: 2024/08/01 19:27:48 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"
#include "../libft/libft.h"

void	merge_strings_with_result(t_minishell *mini, t_token *cmd, int start, int end)
{
	mini->temp_str = mini->result;
	mini->selected_str = start_end_cpy(mini, cmd->str, start, end);
	mini->result = ft_strjoin(mini->result, mini->selected_str);
	printf("mini->result = %s\n", mini->result);
	null_free((void *)&mini->selected_str);
	null_free((void *)&mini->temp_str);
}

static	void	expand_matching_env_variable(t_minishell *mini, t_env *env)
{
	char	*temp_str;

	temp_str = mini->result;
	mini->result = ft_strjoin(mini->result, env->value);
	null_free((void *)&temp_str);
}

int	len_cmd(char *cmd)
{
	int	len;
	
	len = 0;
	while (cmd[len] && ft_isalnum(cmd[len]))
		len++;
	return (len);
}

void	find_env_variables(t_minishell *mini, t_token *cmd)
{
	int		cmd_len;
	t_env	*env;

	cmd_len = len_cmd(&cmd->str[mini->start]);	//! buradan 1 gelme durumunu special check burada olabilir...
	printf("cmd_len = %d\n", cmd_len);
	env = mini->first_env;
	while (env)
	{
		mini->env_name_len = ft_strlen(env->name);
		if (mini->env_name_len == cmd_len && !ft_strncmp(env->name, &cmd->str[mini->start], mini->env_name_len))
		{
			expand_matching_env_variable(mini, env);
			break;
		}
		env = env->next;
	}
	mini->end += cmd_len;
	mini->start = mini->end + 1;
		
}

void	expander_center(t_minishell *mini, t_token *cmd)
{
	mini->start = 0;
	mini->end = -1;
	while (cmd->str[++mini->end])
	{
		printf("mini->start = %d\n", mini->start);
		printf("mini->end = %d\n", mini->end);
		if (cmd->str[mini->end] == '$')
		{
			mini->dolar_index++;
			if (is_special(mini, cmd))
				continue;
			mini->start = mini->end + 1;
			find_env_variables(mini, cmd);
		}
		else
		{
			printf("mini->dolar_array[mini->dolar_index] - 1 = %d\n", mini->dolar_array[mini->dolar_index] - 1);
			mini->end = mini->dolar_array[mini->dolar_index] - 1;
			merge_strings_with_result(mini, cmd, mini->start, mini->dolar_array[mini->dolar_index] - 1);
			mini->start = mini->end + 1;
		}
	}
	printf("WHILE DISINDA\n");
	printf("mini->start = %d\n", mini->start);
	printf("mini->end = %d\n", mini->end);
	null_free((void **)&(cmd->str));
}




//! fonksiyonun struct return etmesi :)
/* t_minishell get_mini(void)
{
	static	t_minishell mini;

	return (mini);
} */
//! 
/* $123456 : out: 23456
$mahmut-ali : out: -ali */



/* void	find_env_variables(t_minishell *mini, t_token *cmd)
{
	bool	flag;
	bool	flag2;
	int		i;
	int		end;
	int		start;
	t_env	*env;

	i = 0;
	start = 0;
	end = -1;
	if (cmd->str[0] == '$')
		start = 1;
	while (cmd->str && cmd->str[++end])
	{
		if (cmd->str[end + 1] && cmd->str[end] == '$')
		{
			write(1, "BURAYA NEDEN GIRIYORSUN\n", 24);
			is_special(&cmd->str[end], &end, &start);
			//!continue;
		}
		if (cmd->str[end] != '$' && cmd->str[end + 1] == '$')
		{
			printf("esat");
			mini->temp_str = mini->result;
			if (cmd->str[end + 1] == '$' && cmd->str[end + 2] == '\0')
				end++;
			mini->selected_str = start_end_cpy(mini, cmd->str, start, end);
			if (start >= 0 && cmd->str[start] == '?')	//! special parameters ifadelerinden sadece $? ifadesini açacağız. Bundan dolayı diğer ifadeleri special parameters atlanmak üzere tasarlamaktayız.
			{
				if (start > 0 && cmd->str[start - 1] == '$')
					start--;
			}
			mini->result = ft_strjoin(mini->result, mini->selected_str);
			printf("1. if\nmini->result = %s\n", mini->result);
			null_free((void *)&mini->selected_str);
			null_free((void *)&mini->temp_str);
			start = end + 2;
		}
		else if (cmd->str[end] == '$')
		{
			printf("2. if\n");
			flag = true;
			flag2 = false;
			env = mini->first_env;
			while (env->next)
			{
				mini->length = ft_strlen(env->name);
				if (!ft_strncmp(env->name, &cmd->str[start], mini->length))
				{
					flag2 = true;
					write(1, "ft_strncmpden geçti\n", 22);
					printf("cmd->str[start + mini->length] = %c\n", cmd->str[start + mini->length]);
					if (!ft_isalnum(cmd->str[start + mini->length]) || !cmd->str[start + mini->length])
					{
						write(1, "ft_isalnumdan geçti\n", 22);
						end += expand_env_variables(mini, env);
						flag = false;
						start = end + 1;
						if (cmd->str[end + 1] != '\0' && cmd->str[end + 2] != '\0' && cmd->str[end + 1] == '$')
							start = end + 2;
					}
					break ;
				}
				env = env->next;
			}
			if (flag && flag2)
			{
				write(1, "flag girdi\n", 11);
				end = mini->dolar_array[i++] + 1;
				printf("cmd->str[end] = %c\n", cmd->str[end]);
				while (cmd->str[end] && (cmd->str[end] != '$' && ft_isalnum(cmd->str[end])))
				{
					end++;
				}
				start = end;
				end--;
				printf("end = %d\n", end);
			}
		}
		else if (cmd->str[end + 1] && cmd->str[end + 1] != '$')
		{
			printf("3. if\n");
			mini->temp_str = mini->result;
			if (start >= 0 && cmd->str[start] == '?')	//! special parameters ifadelerinden sadece $? ifadesini açacağız. Bundan dolayı diğer ifadeleri special parameters atlanmak üzere tasarlamaktayız.
			{
				if (start > 0 && cmd->str[start - 1] == '$')
					start--;
			}
			mini->selected_str = start_end_cpy(mini, cmd->str, start, end);
			mini->result = ft_strjoin(mini->result, mini->selected_str);
				
			printf("mini->result = %s\n", mini->result);
			null_free((void *)&mini->selected_str);
			null_free((void *)&mini->temp_str);
			start = end + 1;
		}
		printf("a\n");
	}
	null_free((void **)&(cmd->str));
} */