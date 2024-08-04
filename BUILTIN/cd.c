/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agungor <agungor@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/08/03 19:03:09 by agungor           #+#    #+#             */
/*   Updated: 2024/08/03 19:08:58 by agungor          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main() {
    // Yeterli bellek ayıralım
    char buffer[100];

    // getcwd işlevini çağır
    if (getcwd(buffer, 46) != NULL) {
        printf("Current working directory: %s\n", buffer);
    } else {
        perror("getcwd");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
