/*
 *  GroupCollector.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class GroupCollector
    {
    public:
        /**
         * Constructor.
         * The GroupCollector is responsible for connecting objects to groups.
         * A group consists of actors and partners. Actors act like selectors.
         * Partners are objects that are influenced by actors. For example a partner appears,
         * when an actor gets clicked.
         * A user defined function can be added to the group. It defines the action to be executed.
         * (again: for example toggling visibility of partner components)
         * @param jsonApp
         * @param layout
         */
        explicit GroupCollector (ObservableTimer& uiTimer, Json jsonApp)
            : uiTimer (uiTimer)
        {
            auto& jsonGroupActions = jsonApp["groupactions"];
            if (!jsonGroupActions.is_null() && jsonGroupActions.is_array())
            {
                this->jsonGroupActions = jsonGroupActions;
            }
            else
                DBG ("Unable to find groupActions property in main object.");
        };

        /**
         * Public interface for initializing groups.
         * @param layout
         */
        void connectGroupsIn (Layout* layout)
        {
            groups = createGroupList (jsonGroupActions, layout);
            layout->setGroups (groups);
        }

    private:
        /**
         * Finds all members that form a group from the actual layout.
         * @param jsonGroupActions The json object that contains group definitions.
         * @param layout The instantiated layout.
         * @return
         */
        std::vector<std::shared_ptr<Group>> createGroupList (Json& jsonGroupActions, Base* layout)
        {
            std::vector<std::shared_ptr<Group>> groups;

            for (auto& jsonGroupAction : jsonGroupActions)
            {
                auto groupAction = findAction (jsonGroupAction);
                auto parameterId = wcas::json::getString (jsonGroupAction, "parameterId", "");
                auto uiParameterId = wcas::json::getString (jsonGroupAction, "uiParameterId", "");
                auto jsonMembers = jsonGroupAction["members"];
                if (jsonMembers.is_null() || !jsonMembers.is_array())
                    continue;

                std::vector<std::shared_ptr<Group::Member>> groupMembers;
                for (auto& jsonMember : jsonMembers)
                {
                    auto toJuceStringVector = [] (const std::vector<std::string>& vec) {
                        std::vector<String> jvec;
                        for (const auto& s : vec)
                            jvec.push_back (s);
                        return jvec;
                    };

                    auto actorNames = jsonMember.at (0).get<std::vector<std::string>>();
                    auto partnerNames = jsonMember.at (1).get<std::vector<std::string>>();
                    auto jActorNames = toJuceStringVector (actorNames);
                    auto jPartnerNames = toJuceStringVector (partnerNames);

                    auto actors = layout->findAll<Base> (jActorNames);
                    auto partners = layout->findAll<Base> (jPartnerNames);

                    std::string id;
                    if (jsonMember.size() == 3)
                        id = jsonMember.at (2).get<std::string>();

                    groupMembers.push_back (std::make_shared<Group::Member> (actors, partners, id));
                }

                groups.push_back (std::make_shared<Group> (uiTimer, groupAction, groupMembers, parameterId, uiParameterId));
            }

            return groups;
        }

        /**
         * Converts a string to an action enum.
         * @param jsonGroupAction A specific group definition.
         * @param defaultFunctionType The default group action to be returned.
         * @return The group action.
         */
        Group::Action findAction (Json& jsonGroupAction, Group::Action defaultAction = Group::Action::GroupOnly)
        {
            auto jsonGroupActionType = jsonGroupAction["type"];
            if (jsonGroupActionType.is_null())
                return defaultAction;

            Group::Action groupAction;
            if (jsonGroupActionType == "switcher")
                groupAction = Group::Action::Switcher;
            else if (jsonGroupActionType == "groupOnly")
                groupAction = Group::Action::GroupOnly;
            else
                return defaultAction;

            return groupAction;
        }

    private:
        ObservableTimer& uiTimer;
        Json jsonGroupActions;
        std::vector<std::shared_ptr<Group>> groups;
    };
}
