#pragma once

#using <System.dll>
#using <System.Windows.Forms.dll>
#using <System.Drawing.dll>
#using <System.Configuration.dll>

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;

public ref class ProfileForm : public Form
{
public:
    ProfileForm()
    {
        InitializeComponent();
        LoadAdminData();
    }

protected:
    ~ProfileForm() {}

private:
    Label^ lblName;
    Label^ lblPosition;
    Label^ lblContact;

    TextBox^ txtName;
    TextBox^ txtPosition;
    TextBox^ txtContact;

    Button^ btnSave;
    Button^ btnClose;

    void InitializeComponent()
    {
        this->Text = "Личный кабинет администратора";
        this->Size = Drawing::Size(400, 300);
        this->StartPosition = FormStartPosition::CenterScreen;
        this->BackColor = Color::WhiteSmoke;

        lblName = gcnew Label();
        lblName->Text = "Имя:";
        lblName->Location = Point(30, 30);
        lblName->Size = Drawing::Size(80, 20);
        this->Controls->Add(lblName);

        txtName = gcnew TextBox();
        txtName->Location = Point(120, 30);
        txtName->Size = Drawing::Size(220, 25);
        this->Controls->Add(txtName);

        lblPosition = gcnew Label();
        lblPosition->Text = "Должность:";
        lblPosition->Location = Point(30, 70);
        lblPosition->Size = Drawing::Size(80, 20);
        this->Controls->Add(lblPosition);

        txtPosition = gcnew TextBox();
        txtPosition->Location = Point(120, 70);
        txtPosition->Size = Drawing::Size(220, 25);
        this->Controls->Add(txtPosition);

        lblContact = gcnew Label();
        lblContact->Text = "Контакт:";
        lblContact->Location = Point(30, 110);
        lblContact->Size = Drawing::Size(80, 20);
        this->Controls->Add(lblContact);

        txtContact = gcnew TextBox();
        txtContact->Location = Point(120, 110);
        txtContact->Size = Drawing::Size(220, 25);
        this->Controls->Add(txtContact);

        btnSave = gcnew Button();
        btnSave->Text = "Сохранить";
        btnSave->Location = Point(70, 180);
        btnSave->Size = Drawing::Size(100, 30);
        btnSave->Click += gcnew EventHandler(this, &ProfileForm::OnSave);
        this->Controls->Add(btnSave);

        btnClose = gcnew Button();
        btnClose->Text = "Закрыть";
        btnClose->Location = Point(200, 180);
        btnClose->Size = Drawing::Size(100, 30);
        btnClose->Click += gcnew EventHandler(this, &ProfileForm::OnClose);
        this->Controls->Add(btnClose);
    }

    // Загружаем данные (захардкоженные)
    void LoadAdminData()
    {
        txtName->Text = "Иван Иванов";
        txtPosition->Text = "Администратор";
        txtContact->Text = "+7 900 123-45-67";
    }

    // Сохраняем данные в Settings или файл (по желанию можно доработать)
    void OnSave(Object^ sender, EventArgs^ e)
    {
        String^ message = "Данные сохранены:\nИмя: " + txtName->Text +
            "\nДолжность: " + txtPosition->Text +
            "\nКонтакт: " + txtContact->Text;
        MessageBox::Show(message, "Профиль сохранён", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    void OnClose(Object^ sender, EventArgs^ e)
    {
        this->Close();
    }
};
