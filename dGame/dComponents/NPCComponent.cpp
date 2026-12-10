#include "NPCComponent.h"

#include "Preconditions.h"
#include "GameMessages.h"

#include <random>

NPCComponent::NPCComponent(Entity* parent, const int32_t componentID, int textID) : Component(parent, componentID) {
	LOG("Registered npc component on object with LOT: %i", m_Parent->GetLOT());
	
	auto radius = 16.0f;
	if (m_Parent->HasVar(u"interaction_distance")) {
		auto interactDistance = m_Parent->GetVar<float>(u"interaction_distance");
		if (interactDistance > 0.0f) radius = interactDistance;
	}
	
	m_Parent->SetProximityRadius(radius, "interaction_distance");

}

NPCComponent::~NPCComponent() {

}

void NPCComponent::Serialize(RakNet::BitStream& outBitStream, bool isInitialUpdate) {
	// UNUSED
	outBitStream.Write0();
}

void NPCComponent::OnProximityUpdate(Entity* entering, std::string name, std::string status) {
	if (!genericTexts.empty() && name == "interaction_distance" && status == "ENTER" && entering->IsPlayer()) {
		LOG("PLAYER ENTERED A PROXIMITY RADIUS");

		// Filter out texts the player is not allowed to see
		struct AllowedText { std::string text; bool isLocalized; };
		std::vector<AllowedText> allowedTexts;
		allowedTexts.reserve(genericTexts.size());
        for (const genericText& entry : genericTexts) {
			// Bad table entry?
			if (entry.id == 0) continue;

			// Does player meet the precondition(s)?
			auto expression = Preconditions::CreateExpression(entry.preconditions);
			if (!expression.Check(entering)) continue;
			
			// Is the text localized?
            bool isLocalized = entry.locStatus > 0;
            std::string text = entry.text;
			if (text.empty() || isLocalized) {
				text = "genericText_" + std::to_string(entry.id) + "_text";
				isLocalized = true;
			}

			// TODO: gate_version check may be needed

            allowedTexts.push_back({ text, isLocalized });
        }
		if (allowedTexts.empty()) return;

		// Select the text
		AllowedText selected = allowedTexts[0];
		if (allowedTexts.size() > 1) {
			static std::mt19937 rng{ std::random_device{}() };
			std::uniform_int_distribution<std::size_t> distribution(0, allowedTexts.size() - 1);
			selected = allowedTexts[distribution(rng)];
		}

		LOG_DEBUG("Sending chat bubble text, LOT: %i TEXT: %s LOCALIZED: %s",
			m_Parent->GetLOT(),
			selected.text.c_str(),
			selected.isLocalized ? "TRUE" : "FALSE"
		);

		// Packet struct appears correct for live client (see 0xe79c10) not sure what the issue is :/
		// GameMessages::SendDisplayChatBubble(m_Parent->GetObjectID(), GeneralUtils::UTF8ToUTF16(selectedText), entering->GetSystemAddress());

		// For now, have the client handle DisplayChatBubble
		GameMessages::SendNotifyClientObject(
			m_Parent->GetObjectID(),
			u"displayChatBubble", // Name
			selected.isLocalized ? 1 : 0, // Is text localized
			0, LWOOBJID_EMPTY, // Unused
			selected.text, // Chat bubble text
			entering->GetSystemAddress() // No broadcast
		);

	}
}

// Sets & Gets

void NPCComponent::SetGenericTexts(const std::vector<genericText>& textData) {
	genericTexts = textData;
}

genericText NPCComponent::GetGenericText(std::size_t index) const {
    if (index >= genericTexts.size()) return { };
    return genericTexts[index];
}


