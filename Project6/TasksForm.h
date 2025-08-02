#pragma once

#using <System.dll>
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace System::Collections::Generic;

public ref class TasksForm : public Form
{
public:
    TasksForm()
    {
        InitializeComponent();
    }

protected:
    ~TasksForm()
    {
    }

private:
    TextBox^ txtNewTask;
    Button^ btnAddTask;
    CheckedListBox^ clbTasks;
    Button^ btnRemoveTask;
    Button^ btnClose;
    List<String^>^ taskList;

    void InitializeComponent()
    {
        // Настройки формы
        this->Text = "Задачи";
        this->Size = Drawing::Size(400, 500);
        this->StartPosition = FormStartPosition::CenterScreen;
        this->BackColor = Color::Lavender;

        taskList = gcnew List<String^>();

        // Поле ввода новой задачи
        txtNewTask = gcnew TextBox();
        txtNewTask->Location = Point(20, 20);
        txtNewTask->Size = Drawing::Size(260, 25);
        this->Controls->Add(txtNewTask);

        // Кнопка добавления задачи
        btnAddTask = gcnew Button();
        btnAddTask->Text = "Добавить задачу";
        btnAddTask->Location = Point(290, 18);
        btnAddTask->Size = Drawing::Size(80, 30);
        btnAddTask->Click += gcnew EventHandler(this, &TasksForm::OnAddTask);
        this->Controls->Add(btnAddTask);

        // Список задач с чекбоксами
        clbTasks = gcnew CheckedListBox();
        clbTasks->Location = Point(20, 60);
        clbTasks->Size = Drawing::Size(350, 330);
        clbTasks->CheckOnClick = true;
        this->Controls->Add(clbTasks);

        // Кнопка удаления отмеченных задач
        btnRemoveTask = gcnew Button();
        btnRemoveTask->Text = "Удалить отмеченные";
        btnRemoveTask->Location = Point(20, 410);
        btnRemoveTask->Size = Drawing::Size(160, 30);
        btnRemoveTask->Click += gcnew EventHandler(this, &TasksForm::OnRemoveTask);
        this->Controls->Add(btnRemoveTask);

        // Кнопка закрытия формы
        btnClose = gcnew Button();
        btnClose->Text = "Закрыть";
        btnClose->Location = Point(210, 410);
        btnClose->Size = Drawing::Size(160, 30);
        btnClose->Click += gcnew EventHandler(this, &TasksForm::OnClose);
        this->Controls->Add(btnClose);
    }

    // Добавление новой задачи
    void OnAddTask(Object^ sender, EventArgs^ e)
    {
        String^ task = txtNewTask->Text->Trim();
        if (!String::IsNullOrEmpty(task))
        {
            taskList->Add(task);
            clbTasks->Items->Add(task, false);
            txtNewTask->Clear();
        }
        else
        {
            MessageBox::Show("Введите текст задачи.", "Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Warning);
        }
    }

    // Удаление отмеченных задач
    void OnRemoveTask(Object^ sender, EventArgs^ e)
    {
        // Идём с конца, чтобы индексы не сбивались
        for (int i = clbTasks->Items->Count - 1; i >= 0; --i)
        {
            if (clbTasks->GetItemChecked(i))
            {
                String^ task = clbTasks->Items[i]->ToString();
                clbTasks->Items->RemoveAt(i);
                taskList->Remove(task);
            }
        }
    }

    // Закрытие формы
    void OnClose(Object^ sender, EventArgs^ e)
    {
        this->Close();
    }
};
