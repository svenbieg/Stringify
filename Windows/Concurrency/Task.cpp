//==========
// Task.cpp
//==========

#include "Task.h"


//=======
// Using
//=======

#include "Concurrency/DispatchedQueue.h"
#include "Concurrency/WriteLock.h"

using namespace Collections;


//===========
// Namespace
//===========

namespace Concurrency {


//==================
// Con-/Destructors
//==================

Task::~Task()
{
if(m_Thread!=NULL)
	{
	CloseHandle(m_Thread);
	m_Thread=NULL;
	}
if(m_Then)
	{
	delete m_Then;
	m_Then=nullptr;
	}
s_Tasks.remove(m_Id);
}


//========
// Common
//========

VOID Task::Cancel()
{
if(m_Thread==NULL)
	return;
Cancelled=true;
}

Handle<Task> Task::Create(VOID (*proc)(), Handle<String> name, UINT stack_size)
{
auto task=TaskProcedure::Create(proc, std::forward<Handle<String>>(name), stack_size);
RunDeferred(task);
return task;
}

Handle<Task> Task::Get()
{
DWORD id=GetCurrentThreadId();
Task* task=nullptr;
s_Tasks.try_get(id, &task);
return task;
}

VOID Task::Sleep(UINT ms)
{
Task::ThrowIfMain();
::Sleep(ms);
}

VOID Task::SleepMicroseconds(UINT us)
{
Task::ThrowIfMain();
}


//============================
// Con-/Destructors Protected
//============================

Task::Task(Handle<String>&& name, UINT stack_size):
Cancelled(false),
m_Id(0),
m_Name(std::move(name)),
m_Status(Status::Success),
m_Then(nullptr),
m_This(this),
m_Thread(NULL)
{
m_Thread=CreateThread(nullptr, stack_size, TaskProc, this, CREATE_SUSPENDED, &m_Id);
if(m_Thread==INVALID_HANDLE_VALUE)
	m_Thread=NULL;
if(!m_Thread)
	throw InvalidArgumentException();
s_Tasks.add(m_Id, this);
}


//================
// Common Private
//================

VOID Task::RunDeferred(Handle<Task> task)
{
DispatchedQueue::Append(task, [task]()
	{
	DispatchedQueue::Append(task, [task]()
		{
		ResumeThread(task->m_Thread);
		});
	});
}

DWORD WINAPI Task::TaskProc(VOID* param)
{
Handle<Task> task=(Task*)param;
task->m_This=nullptr;
Status status=Status::Success;
try
	{
	task->Run();
	}
catch(Exception& e)
	{
	status=e.GetStatus();
	}
catch(Status s)
	{
	status=s;
	}
catch(...)
	{
	status=Status::Error;
	}
task->m_Status=status;
if(task->m_Then)
	{
	DispatchedQueue::Append(task->m_Then);
	task->m_Then=nullptr;
	}
task=nullptr;
return 0;
}

shared_map<DWORD, Task*> Task::s_Tasks;

}
