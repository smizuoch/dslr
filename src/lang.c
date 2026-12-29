/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lang.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: smizuoch <smizuoch@student.42tokyo.jp>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/29 16:00:00 by smizuoch          #+#    #+#             */
/*   Updated: 2026/12/29 16:00:00 by smizuoch         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "svg.h"
#include <stdlib.h>
#include <string.h>

static const char *const	g_ja[][2] = {
{"Gryffindor", "グリフィンドール"},
{"Hufflepuff", "ハッフルパフ"},
{"Ravenclaw", "レイブンクロー"},
{"Slytherin", "スリザリン"},
{"Arithmancy", "数占い"},
{"Astronomy", "天文学"},
{"Herbology", "薬草学"},
{"Defense Against the Dark Arts", "闇の魔術に対する防衛術"},
{"Divination", "占い学"},
{"Muggle Studies", "マグル学"},
{"Ancient Runes", "古代ルーン文字学"},
{"History of Magic", "魔法史"},
{"Transfiguration", "変身術"},
{"Potions", "魔法薬学"},
{"Care of Magical Creatures", "魔法生物飼育学"},
{"Charms", "呪文学"},
{"Flying", "飛行術"},
{"Largest gap between two houses (KS distance, 0 = identical)",
	"寮どうしの分布の差の最大値（KS距離、0 = 同じ分布）"},
{"Most homogeneous course", "寮による差が最も小さい科目"},
{"Most similar features", "最も似ている2つの特徴量"},
{"correlation", "相関係数"},
{"Plot written to", "グラフの出力先:"},
{NULL, NULL}};

/* The Japanese for text when DSLR_LANG is "ja", text itself otherwise. */
const char	*tr(const char *text)
{
	const char	*lang;
	size_t		i;

	lang = getenv("DSLR_LANG");
	if (!lang || strcmp(lang, "ja"))
		return (text);
	i = 0;
	while (g_ja[i][0])
	{
		if (!strcmp(g_ja[i][0], text))
			return (g_ja[i][1]);
		i++;
	}
	return (text);
}
