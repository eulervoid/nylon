/*
 *  Group.h
 *  Nylon
 *
 *  Copyright (c) 2017 Thomas Meerpohl
 *
 *  SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace wcas
{

    class Group : public UiStateObserver,
                  public AudioStateObserver
    {
    public:
        /**
         * Defines how group members interact with each other.
         * GroupOnly: Elements are simply grouped. That means only one of them can be "active" at a time.
         * Switcher: Actors toggle visibility of their partners.
         */
        enum Action {
            GroupOnly,
            Switcher
        };

        /**
         * A group member class.
         * For the most part this is only a wrapper class for actors and partners.
         */
        class Member : private MouseListener
        {
        public:
            /**
             * Constructor
             * @param actors
             * @param partners
             */
            Member (std::vector<Base*> actors, std::vector<Base*> partners, String id = "")
                : actors (std::move (actors)),
                  partners (std::move (partners)),
                  id (std::move (id))
            {
            }

            /**
             * Backlink to the group as a whole.
             * The member should be part of the group for this to make sense.
             * @param group
             */
            void setGroup (Group* group)
            {
                this->group = group;
            }

            void initializeListeners()
            {
                addListeners (actors);
            }

            /**
             * Set active status of this member and apply an action.
             * @param active
             * @param actionToApply
             */
            void setActive (bool active, Action actionToApply, Base* actor)
            {
                this->active = active;
                for (auto* a : actors)
                    if (!actor || a == actor)
                        a->setActiveInGroup (active);
                apply (actionToApply);
            }

            std::vector<Base*>& getActors()
            {
                return actors;
            }

        private:
            /**
             * Add listeners to all actors.
             * @param actors
             */
            void addListeners (std::vector<Base*>& actors)
            {
                for (auto* actor : actors)
                    actor->addMouseListener (this, true);
            }

            /**
             * A actor of this member got clicked with the left button. Act!
             * @param event
             */
            void mouseDown (const MouseEvent& event) override
            {
                if (event.mods == ModifierKeys::leftButtonModifier && group)
                {
                    if (auto* p = group->getParameter())
                        p->beginChangeGesture();

                    for (auto* actor : actors)
                        if (actor == event.eventComponent || actor->isParentOf (event.eventComponent))
                            group->memberClicked (this, actor, sendNotification);
                }
            }

            /**
             * A actor of this member got clicked. Act!
             * @param event
             */
            void mouseUp (const MouseEvent& event) override
            {
                if (group)
                    if (auto* p = group->getParameter())
                        p->endChangeGesture();
            }

            /**
             * Apply an action to this member.
             * @param action
             */
            void apply (Action action)
            {
                switch (action)
                {
                    case GroupOnly:
                        break;
                    case Switcher:
                        switcher();
                        break;
                }
            }

            /**
             * Toggle visibility of partners associated with this member.
             */
            void switcher()
            {
                for (auto partner : partners)
                {
                    if (partner->isVisible() != active)
                    {
                        partner->setVisible (active);
                        if (active)
                            partner->toFront (false);
                    }
                }
            }

        private:
            std::vector<Base*> actors;
            std::vector<Base*> partners;
            bool active;
            Group* group;
            String id;
        };

        /**
         * Constructor.
         * @param action The type of action to apply to this group.
         * @param members The list of group members that form this group
         */
        Group (ObservableTimer& uiTimer, Action action, std::vector<std::shared_ptr<Group::Member>> members, String parameterId, String uiParameter)
            : AudioStateObserver (uiTimer),
              action (action),
              members (std::move (members))
        {
            registerParameter (parameterId);
            registerUiParameterId (std::move (uiParameter));
            connectMembers();
        }

        /**
         * Gets called, when a member was clicked.
         * Will turn that member active and all other inactive
         * @param clicked
         */
        void memberClicked (Member* clicked, Base* actor, NotificationType notificationType)
        {
            // deactivate all inactive members
            for (auto&& member : members)
                member->setActive (false, action, nullptr);

            for (auto&& member : members)
                if (clicked == member.get())
                {
                    member->setActive (true, action, actor);
                    if (notificationType == sendNotification)
                    {
                        auto idx = std::distance (members.begin(), std::find (members.begin(), members.end(), member));

                        if (auto* p = getParameter())
                            p->setValueDenormalized ((float) idx);

                        setParameterFromUi (getSingleUiParameter(), static_cast<int> (idx));
                    }
                }
        }

        void uiChoiceParameterChanged (const String& uiParameterId, int index) override
        {
            if (uiParameterId == getSingleUiParameter())
                if (index >= 0 && index < members.size())
                    memberClicked (members[index].get(), nullptr, dontSendNotification);
        }

        void parameterUpdated() override
        {
            if (auto* p = getParameter())
            {
                auto choiceValue = roundToIntAccurate (p->getValueDenormalized());
                if (choiceValue >= 0 && choiceValue < members.size())
                    memberClicked (members[choiceValue].get(), nullptr, dontSendNotification);
            }
        }

    private:
        /**
         * Connects members to a group.
         */
        void connectMembers()
        {
            switch (action)
            {
                case GroupOnly:
                case Switcher:
                    for (auto& member : members)
                    {
                        member->initializeListeners();
                        member->setGroup (this);
                    }
                    enableFirst();
                    break;
            }
        }

        /**
         * Enables the first element of the group.
         */
        void enableFirst()
        {
            for (auto&& member : members)
            {
                auto actors = members.front()->getActors();
                member->setActive (member.get() == members.front().get(), action, actors.empty() ? nullptr : actors.front());
            }
        }

    private:
        Action action;
        std::vector<std::shared_ptr<Group::Member>> members;
    };

}
