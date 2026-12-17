//1.Создайте класс BankAccount с полями: AccountNumber, OwnerName, Balance. Реализуйте XML-сериализацию и десериализацию списка счетов.
//2. Добавьте поле PinCode с атрибутом [XmlIgnore] и убедитесь, что оно не сохраняется.

using System;
using System.Xml.Serialization;
using System.Collections.Generic;
using System.IO;
public class BankAccount
{
    public string AccountNumber { get; set; }
    public string OwnerName { get; set; }
    public int Balance { get; set; }
    [XmlIgnore]
    public int PinCode { get; set; }
    public BankAccount() { }
    public BankAccount(string accountNumber, string ownerName, int balance, int pincode)
    {
        AccountNumber = accountNumber;
        OwnerName = ownerName;
        Balance = balance;
        PinCode = pincode;
    }

    public string GetInfo()
    {
        return $"Счет {AccountNumber}, Имя {OwnerName}, баланс {Balance}, Пин-Код {PinCode}";
    }
}

class Program
{
    static void Main()
    {
        string files = "accounts.xml";
        var accounts = new List<BankAccount>
        {
            new BankAccount("4081781000001", "Name1", 15000, 1234),
            new BankAccount("4081781000002", "Name2", 42300, 5678)
        };
        XmlSerializer xmlSerializer = new XmlSerializer(typeof(List<BankAccount>));
        using (FileStream fs = new FileStream(files, FileMode.Create))
        {
            xmlSerializer.Serialize(fs, accounts);
        }
        Console.WriteLine("Содержимое XML-файла:");
        Console.WriteLine(File.ReadAllText(files));
        List <BankAccount> newAccounts;
        using (FileStream fs = new FileStream(files, FileMode.Open))
        {
            newAccounts = (List<BankAccount>)xmlSerializer.Deserialize(fs);
        }
        foreach (var line in newAccounts)
        {
            Console.WriteLine(line.GetInfo());
        }
    }
}