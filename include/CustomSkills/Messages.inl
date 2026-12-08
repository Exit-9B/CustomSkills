/**
 * @file Messages.inl
 *
 * Copyright (c) Parapets
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include "Messages.h"

#include <algorithm>
#include <cstring>

namespace CustomSkills
{
	inline bool QuerySkillRegistered(
		const SKSE::MessagingInterface::Message* a_msg,
		SkillRegisteredMessage& a_out)
	{
		if (!a_msg || std::strcmp(a_msg->sender, "CustomSkills") != 0 ||
			a_msg->type != kSkillRegistered || !a_msg->data) {
			return false;
		}

		// A newer sender may provide more fields than we know, and an older one fewer
		const auto size =
			(std::min)(static_cast<std::size_t>(a_msg->dataLen), sizeof(SkillRegisteredMessage));

		a_out = {};
		std::memcpy(&a_out, a_msg->data, size);
		return true;
	}
}
