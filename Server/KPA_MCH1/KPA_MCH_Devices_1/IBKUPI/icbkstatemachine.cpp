// icbkstatemachine.cpp - реализация функций класса IcbkStateMachine

#include "icbkstatemachine.h"

IcbkStateMachine::IcbkStateMachine(QString name, int states_number, QObject* parent) :
	QStateMachine(parent),
	current_state_(0),
	timer_(this),
	command_number_(NULL_COMMAND)
{
	this->setObjectName(name);

	timer_.setSingleShot(true);
	connect(&timer_, SIGNAL(timeout()), this, SIGNAL(nexts()));
	connect(this, SIGNAL(stopped()), &timer_, SLOT(stop()));

	QState* working_states = new QState(this);
	QFinalState* final = new QFinalState(working_states);

	for(int i = 0; i < states_number; i++)
	{
		states_.append(new QState(working_states));
		if(i)
			states_[i-1]->addTransition(this, SIGNAL(nexts()), states_[i]);
	}
	states_.last()->addTransition(this, SIGNAL(nexts()), final);

	if(states_.size())
		this->setInitialState(states_.first());
}

IcbkStateMachine::~IcbkStateMachine()
{

}

void IcbkStateMachine::checkCommand(KsusRackCommand* command)
{
	if (this->isRunning() && (command->getNumber() == command_number_))
	{
		switch(command->getStatus())
		{
			case ksus_rack_codes::success:	command_number_ = NULL_COMMAND;
											emit nexts();
											break;
			case ksus_rack_codes::connection_error:
			case ksus_rack_codes::timeout:
			case ksus_rack_codes::error:	command_number_ = NULL_COMMAND;
											stop();
											break;
			default: break;
		}
	}
}