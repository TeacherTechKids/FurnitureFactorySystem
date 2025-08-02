#pragma once

#using <System.dll>
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>
#using <System.Data.dll>
#using <System.ComponentModel.dll>

#include "CreateOrderForm.h"
#include "ArchiveForm.h"
#include "MaterialsForm.h"
#include "ProductionForm.h"
#include "TasksForm.h"
#include "ProfileForm.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;

public ref class MainForm : public Form
{
public:
    MainForm(void)
    {
        InitializeComponent();

        // Создаём один экземпляр формы архива и сразу показываем (либо можно отложить Show до клика)
        archiveForm = gcnew ArchiveForm();
        archiveForm->Show();
    }

protected:
    ~MainForm()
    {
        if (components) delete components;
    }

private:
    // Кнопки главного меню
    Button^ btnCreateOrder;
    Button^ btnArchive;
    Button^ btnMaterials;
    Button^ btnProduction;
    Button^ btnTasks;
    Button^ btnProfile;
    Button^ btnExit;

    // Форма-архив, в которую будем складывать заказы
    ArchiveForm^ archiveForm;

    System::ComponentModel::Container^ components;

    void InitializeComponent(void)
    {
        this->components = gcnew System::ComponentModel::Container();

        // Создать кнопку — Создание заказа
        btnCreateOrder = gcnew Button();
        btnCreateOrder->Text = "Создание заказа";
        btnCreateOrder->Size = Drawing::Size(200, 40);
        btnCreateOrder->Location = Drawing::Point(100, 30);
        btnCreateOrder->BackColor = Color::MediumPurple;
        btnCreateOrder->ForeColor = Color::White;
        btnCreateOrder->Click += gcnew EventHandler(this, &MainForm::btnCreateOrder_Click);
        this->Controls->Add(btnCreateOrder);

        // Кнопка — Открыть архив
        btnArchive = gcnew Button();
        btnArchive->Text = "Архив заказов";
        btnArchive->Size = Drawing::Size(200, 40);
        btnArchive->Location = Drawing::Point(100, 85);
        btnArchive->BackColor = Color::MediumPurple;
        btnArchive->ForeColor = Color::White;
        btnArchive->Click += gcnew EventHandler(this, &MainForm::btnArchive_Click);
        this->Controls->Add(btnArchive);

        // Кнопка — Заказ материалов
        btnMaterials = gcnew Button();
        btnMaterials->Text = "Заказ материалов";
        btnMaterials->Size = Drawing::Size(200, 40);
        btnMaterials->Location = Drawing::Point(100, 140);
        btnMaterials->BackColor = Color::MediumPurple;
        btnMaterials->ForeColor = Color::White;
        btnMaterials->Click += gcnew EventHandler(this, &MainForm::btnMaterials_Click);
        this->Controls->Add(btnMaterials);

        // Кнопка — Производство
        btnProduction = gcnew Button();
        btnProduction->Text = "Производство";
        btnProduction->Size = Drawing::Size(200, 40);
        btnProduction->Location = Drawing::Point(100, 195);
        btnProduction->BackColor = Color::MediumPurple;
        btnProduction->ForeColor = Color::White;
        btnProduction->Click += gcnew EventHandler(this, &MainForm::btnProduction_Click);
        this->Controls->Add(btnProduction);

        // Кнопка — Задачи
        btnTasks = gcnew Button();
        btnTasks->Text = "Задачи";
        btnTasks->Size = Drawing::Size(200, 40);
        btnTasks->Location = Drawing::Point(100, 250);
        btnTasks->BackColor = Color::MediumPurple;
        btnTasks->ForeColor = Color::White;
        btnTasks->Click += gcnew EventHandler(this, &MainForm::btnTasks_Click);
        this->Controls->Add(btnTasks);

        // Кнопка — Личный кабинет
        btnProfile = gcnew Button();
        btnProfile->Text = "Личный кабинет";
        btnProfile->Size = Drawing::Size(200, 40);
        btnProfile->Location = Drawing::Point(100, 305);
        btnProfile->BackColor = Color::MediumPurple;
        btnProfile->ForeColor = Color::White;
        btnProfile->Click += gcnew EventHandler(this, &MainForm::btnProfile_Click);
        this->Controls->Add(btnProfile);

        // Кнопка — Выход
        btnExit = gcnew Button();
        btnExit->Text = "Выход";
        btnExit->Size = Drawing::Size(200, 40);
        btnExit->Location = Drawing::Point(100, 360);
        btnExit->BackColor = Color::MediumPurple;
        btnExit->ForeColor = Color::White;
        btnExit->Click += gcnew EventHandler(this, &MainForm::btnExit_Click);
        this->Controls->Add(btnExit);

        // Форматирование самой формы
        this->Text = "АИС мебельного предприятия";
        this->Size = Drawing::Size(400, 450);
        this->StartPosition = FormStartPosition::CenterScreen;
        this->BackColor = Color::LavenderBlush;
    }

    // Обработчики
    void btnCreateOrder_Click(Object^, EventArgs^)
    {
        // Передаём ссылку на форму архива
        CreateOrderForm^ form = gcnew CreateOrderForm(archiveForm);
        form->ShowDialog();
    }

    void btnArchive_Click(Object^, EventArgs^)
    {
        // Показываем уже существующий архив
        archiveForm->BringToFront();
        archiveForm->Show();
    }

    void btnMaterials_Click(Object^, EventArgs^)
    {
        MaterialsForm^ form = gcnew MaterialsForm(archiveForm);
        form->ShowDialog();

    }

    void btnProduction_Click(Object^, EventArgs^)
    {
        ProductionForm^ form = gcnew ProductionForm(archiveForm);
        form->ShowDialog();
    }

    void btnTasks_Click(Object^, EventArgs^)
    {
        TasksForm^ form = gcnew TasksForm();
        form->ShowDialog();
    }

    void btnProfile_Click(Object^, EventArgs^)
    {
        ProfileForm^ form = gcnew ProfileForm();
        form->ShowDialog();
    }

    void btnExit_Click(Object^, EventArgs^)
    {
        Application::Exit();
    }
};
