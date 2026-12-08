/**
 * @file Messages.h
 *
 * Copyright (c) Parapets
 * SPDX-License-Identifier: MIT
 */

#pragma once

#include "Stubs.h"

#include <type_traits>

#include "RE/A/ActorValues.h"
#include "SKSE/Interfaces.h"

namespace RE
{
	class ActorValueInfo;
	class TESForm;
	class TESGlobal;
}

namespace CustomSkills
{
	/**
	 * Payload of kSkillRegistered.
	 *
	 * The message data itself is only valid while the message is being handled, so copy the fields
	 * you need. The pointers it holds stay valid until the next kSkillsCleared.
	 *
	 * New fields are only ever added at the end, and kVersion is raised with them. Check version
	 * before reading a field that was added after version 1.
	 */
	struct SkillRegisteredMessage
	{
		enum
		{
			kVersion = 1,
		};

		/**
		 * Version of the struct known to the sender.
		 */
		std::uint32_t version;

		/**
		 * Placeholder actor value that stands for the skill while its group's menu is open.
		 * It is unique only within the group, so use it together with groupID. 
		 * See CustomSkillsInterface::GetCurrentGroupID.
		 */
		RE::ActorValue actorValue;

		/**
		 * ID of the skill, case-insensitive.
		 */
		const char* skillID;

		/**
		 * ID of the group whose menu contains the skill, case-insensitive.
		 */
		const char* groupID;

		/**
		 * Actor value info created for this skill. 
		 * Holds its name (fullName), experience formula (skill) and perk tree (perkTree).
		 */
		RE::ActorValueInfo* info;

		/**
		 * Translated description, may be empty.
		 */
		const char* description;

		/**
		 * Skill level, may be null.
		 */
		RE::TESGlobal* level;

		/**
		 * Progress to the next level from 0 to 1, may be null.
		 */
		RE::TESGlobal* xp;

		/**
		 * Legendary count, may be null.
		 */
		RE::TESGlobal* legendary;

		/**
		 * Perk points shared by the group, null if it uses the player's.
		 */
		RE::TESGlobal* perkPoints;

		/**
		 * Form with the keyword CustomSkillAdvance_<id>. 
		 * It is the advance object while Mod Skill Use perks apply to this skill's experience, so their conditions can check the keyword.
		 * Null if the skill has no "id" in its config or no such keyword exists.
		 */
		RE::TESForm* advanceObject;
	};
	static_assert(sizeof(SkillRegisteredMessage) == 0x50);

	/**
	 * Try to get the data of a kSkillRegistered message.
	 *
	 * @param[in]  a_msg  The message sent by Custom Skills Framework.
	 * @param[out] a_out  The variable to copy the data into, if present.
	 *
	 * @return Whether the message was a kSkillRegistered message.
	 */
	bool QuerySkillRegistered(
		const SKSE::MessagingInterface::Message* a_msg,
		SkillRegisteredMessage& a_out);
}

#include "Messages.inl"
