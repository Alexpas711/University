#include "stdafx.h"
#include "FST.h"
#include "Lex.h"
#include <cstring>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <string>

namespace Lexer
{
	FST::FST typeInteger("", 8,
		FST::NODE(1, FST::RELATION('i', 1)),
		FST::NODE(1, FST::RELATION('n', 2)),
		FST::NODE(1, FST::RELATION('t', 3)),
		FST::NODE(1, FST::RELATION('e', 4)),
		FST::NODE(1, FST::RELATION('g', 5)),
		FST::NODE(1, FST::RELATION('e', 6)),
		FST::NODE(1, FST::RELATION('r', 7)),
		FST::NODE()
	);

	FST::FST typeString("", 7,
		FST::NODE(1, FST::RELATION('s', 1)),
		FST::NODE(1, FST::RELATION('t', 2)),
		FST::NODE(1, FST::RELATION('r', 3)),
		FST::NODE(1, FST::RELATION('i', 4)),
		FST::NODE(1, FST::RELATION('n', 5)),
		FST::NODE(1, FST::RELATION('g', 6)),
		FST::NODE()
	);

	FST::FST typeFunction("", 9,
		FST::NODE(1, FST::RELATION('f', 1)),
		FST::NODE(1, FST::RELATION('u', 2)),
		FST::NODE(1, FST::RELATION('n', 3)),
		FST::NODE(1, FST::RELATION('c', 4)),
		FST::NODE(1, FST::RELATION('t', 5)),
		FST::NODE(1, FST::RELATION('i', 6)),
		FST::NODE(1, FST::RELATION('o', 7)),
		FST::NODE(1, FST::RELATION('n', 8)),
		FST::NODE()
	);

	FST::FST typeDeclare("", 8,
		FST::NODE(1, FST::RELATION('d', 1)),
		FST::NODE(1, FST::RELATION('e', 2)),
		FST::NODE(1, FST::RELATION('c', 3)),
		FST::NODE(1, FST::RELATION('l', 4)),
		FST::NODE(1, FST::RELATION('a', 5)),
		FST::NODE(1, FST::RELATION('r', 6)),
		FST::NODE(1, FST::RELATION('e', 7)),
		FST::NODE()
	);

	FST::FST typeReturn("", 7,
		FST::NODE(1, FST::RELATION('r', 1)),
		FST::NODE(1, FST::RELATION('e', 2)),
		FST::NODE(1, FST::RELATION('t', 3)),
		FST::NODE(1, FST::RELATION('u', 4)),
		FST::NODE(1, FST::RELATION('r', 5)),
		FST::NODE(1, FST::RELATION('n', 6)),
		FST::NODE()
	);

	FST::FST typeMain("", 5,
		FST::NODE(1, FST::RELATION('m', 1)),
		FST::NODE(1, FST::RELATION('a', 2)),
		FST::NODE(1, FST::RELATION('i', 3)),
		FST::NODE(1, FST::RELATION('n', 4)),
		FST::NODE()
	);

	FST::FST typePrint("", 6,
		FST::NODE(1, FST::RELATION('p', 1)),
		FST::NODE(1, FST::RELATION('r', 2)),
		FST::NODE(1, FST::RELATION('i', 3)),
		FST::NODE(1, FST::RELATION('n', 4)),
		FST::NODE(1, FST::RELATION('t', 5)),
		FST::NODE()
	);

	FST::FST typeIdentificator("", 2,
		FST::NODE(52,
			FST::RELATION('a', 0), FST::RELATION('b', 0), FST::RELATION('c', 0), FST::RELATION('d', 0),
			FST::RELATION('e', 0), FST::RELATION('f', 0), FST::RELATION('g', 0), FST::RELATION('h', 0),
			FST::RELATION('i', 0), FST::RELATION('j', 0), FST::RELATION('k', 0), FST::RELATION('l', 0),
			FST::RELATION('m', 0), FST::RELATION('n', 0), FST::RELATION('o', 0), FST::RELATION('p', 0),
			FST::RELATION('q', 0), FST::RELATION('r', 0), FST::RELATION('s', 0), FST::RELATION('t', 0),
			FST::RELATION('u', 0), FST::RELATION('v', 0), FST::RELATION('w', 0), FST::RELATION('x', 0),
			FST::RELATION('y', 0), FST::RELATION('z', 0),
			FST::RELATION('a', 1), FST::RELATION('b', 1), FST::RELATION('c', 1), FST::RELATION('d', 1),
			FST::RELATION('e', 1), FST::RELATION('f', 1), FST::RELATION('g', 1), FST::RELATION('h', 1),
			FST::RELATION('i', 1), FST::RELATION('j', 1), FST::RELATION('k', 1), FST::RELATION('l', 1),
			FST::RELATION('m', 1), FST::RELATION('n', 1), FST::RELATION('o', 1), FST::RELATION('p', 1),
			FST::RELATION('q', 1), FST::RELATION('r', 1), FST::RELATION('s', 1), FST::RELATION('t', 1),
			FST::RELATION('u', 1), FST::RELATION('v', 1), FST::RELATION('w', 1), FST::RELATION('x', 1),
			FST::RELATION('y', 1), FST::RELATION('z', 1)
		),
		FST::NODE()
	);

	FST::FST typeNumbLiteral("", 2,
		FST::NODE(20,
			FST::RELATION('0', 0), FST::RELATION('1', 0), FST::RELATION('2', 0), FST::RELATION('3', 0), FST::RELATION('4', 0),
			FST::RELATION('5', 0), FST::RELATION('6', 0), FST::RELATION('7', 0), FST::RELATION('8', 0), FST::RELATION('9', 0),
			FST::RELATION('0', 1), FST::RELATION('1', 1), FST::RELATION('2', 1), FST::RELATION('3', 1), FST::RELATION('4', 1),
			FST::RELATION('5', 1), FST::RELATION('6', 1), FST::RELATION('7', 1), FST::RELATION('8', 1), FST::RELATION('9', 1)),
		FST::NODE()
	);

	struct Token
	{
		std::string text;
		int line;
		int col;
	};

	bool check(const std::string& s, FST::FST fst)
	{
		fst.string = s.c_str();
		fst.position = -1;
		fst.rstates = new short[fst.nstates];
		memset(fst.rstates, 0xff, sizeof(short) * fst.nstates);
		fst.rstates[0] = 0;

		bool result = FST::execute(fst);
		delete[] fst.rstates;
		return result;
	}

	void Run(LT::LexTable& lextable, IT::IdTable& idtable, In::IN in, Parm::PARM parm)
	{

		std::ofstream fout("test_out.txt");

		int lineNumber = 1;
		int colNumber = 1;
		int tokStartCol = 1;
		std::string bufWord = "";
		bool fCo = true;

		std::vector<Token> words;

		auto flush = [&]()
			{
				if (!bufWord.empty())
				{
					words.push_back({ bufWord, lineNumber, tokStartCol });
					bufWord = "";
				}
			};


		for (int i = 0; in.text[i] != '\0'; i++)
		{
			unsigned char ch = in.text[i];

			if (ch == '|' || ch == '\n')
			{
				flush();
				lineNumber++;
				colNumber = 1;
				continue;
			}
			if (ch == '\r') continue;

			if (bufWord.empty()) tokStartCol = colNumber;

			if (ch == '\'' && fCo)
			{
				flush();
				fCo = false;
				bufWord += (char)ch;
			}
			else if (ch == '\'' && !fCo)
			{
				bufWord += (char)ch;
				flush();
				fCo = true;
			}
			else if (!fCo)
			{
				bufWord += (char)ch;
			}
			else if (ch == ' ' || ch == '\t')
			{
				flush();
			}
			else if (ch == ',' || ch == ';' || ch == '{' || ch == '}' ||
				ch == '(' || ch == ')' || ch == '*' || ch == '/' ||
				ch == '+' || ch == '-' || ch == '=')
			{
				flush();
				words.push_back({ std::string(1, (char)ch), lineNumber, colNumber });
			}
			else
			{
				bufWord += (char)ch;
			}
			colNumber++;
		}
		flush();
		std::string currentScope = "";
		int literalCounter = 1;

		for (size_t i = 0; i < words.size(); i++)
		{

			std::string lex = words[i].text;

			if (check(lex, typeInteger))
			{
				LT::Add(lextable, { LEX_INTEGER, words[i].line });
			}
			else if (check(lex, typeString))
			{
				LT::Add(lextable, { LEX_STRING, words[i].line });
			}
			else if (check(lex, typeFunction))
			{
				LT::Add(lextable, { LEX_FUNCTION, words[i].line });
			}
			else if (check(lex, typeDeclare))
			{
				LT::Add(lextable, { LEX_DECLARE, words[i].line });
			}
			else if (check(lex, typePrint))
			{
				LT::Add(lextable, { LEX_PRINT, words[i].line });
			}
			else if (check(lex, typeReturn))
			{
				LT::Add(lextable, { LEX_RETURN, words[i].line });
			}
			else if (check(lex, typeMain))
			{
				LT::Add(lextable, { LEX_MAIN, words[i].line });
				currentScope = "main";
			}
			else if (lex == "{")
			{
				LT::Add(lextable, { LEX_LEFTBRACE, words[i].line });
			}
			else if (lex == "}")
			{
				LT::Add(lextable, { LEX_BRACELET, words[i].line });
				currentScope = "";
			}
			else if (lex == "(") LT::Add(lextable, { LEX_LEFTHESIS, words[i].line });
			else if (lex == ")") LT::Add(lextable, { LEX_RIGHTHESIS, words[i].line });
			else if (lex == ";") LT::Add(lextable, { LEX_SEMICOLON, words[i].line });
			else if (lex == ",") LT::Add(lextable, { LEX_COMMA, words[i].line });
			else if (lex == "+") LT::Add(lextable, { LEX_PLUS, words[i].line });
			else if (lex == "-") LT::Add(lextable, { LEX_MINUS, words[i].line });
			else if (lex == "*") LT::Add(lextable, { LEX_STAR, words[i].line });
			else if (lex == "/") LT::Add(lextable, { LEX_DIRSLASH, words[i].line });
			else if (lex == "=") LT::Add(lextable, { LEX_EQUALS, words[i].line });

			else if (check(lex, typeIdentificator))
			{

				if (lex.length() > ID_MAXSIZE)
				{
					lex = lex.substr(0, ID_MAXSIZE);
				}

				std::string finalId = lex;
				IT::IDTYPE idtype = IT::V;
				IT::IDDATATYPE iddatatype = IT::INT;
				bool isDeclaringContext = false;


				if (i >= 1 && words[i - 1].text == "function")
				{
					idtype = IT::F;
					currentScope = lex;
					if (i >= 2 && words[i - 2].text == "string") iddatatype = IT::STR;
					else if (i >= 2 && words[i - 2].text == "integer") iddatatype = IT::INT;
					isDeclaringContext = true;
				}
				else if (i >= 2 && words[i - 2].text == "declare")
				{
					idtype = IT::V;
					iddatatype = (words[i - 1].text == "string") ? IT::STR : IT::INT;
					isDeclaringContext = true;
				}
				else if (i >= 1 && (words[i - 1].text == "integer" || words[i - 1].text == "string"))
				{
					idtype = IT::P;
					iddatatype = (words[i - 1].text == "string") ? IT::STR : IT::INT;
					isDeclaringContext = true;
				}

				int idx = IT::IsId(idtable, finalId);

				if (idx == TI_NULLIDX)
				{
					if (!isDeclaringContext)
					{

						throw ERROR_THROW_IN(121, words[i].line, words[i].col);
					}

					IT::Entry ent;
					ent.id = finalId;
					ent.iddatatype = iddatatype;
					ent.idtype = idtype;
					ent.idxfirstLE = lextable.size;
					ent.value.vint = TI_INT_DEFAULT;
					IT::Add(idtable, ent);
					idx = idtable.size - 1;
				}
				else if (!isDeclaringContext)
				{

					IT::Entry declaredEnt = IT::GetEntry(idtable, idx);

					if (i + 2 < words.size() && words[i + 1].text == "=")
					{
						const std::string& rhs = words[i + 2].text;
						bool rhsIsStringLiteral = (rhs.size() >= 2 && rhs.front() == '\'' && rhs.back() == '\'');
						bool rhsTypeKnown = true;
						IT::IDDATATYPE rhsType = IT::INT;

						if (rhsIsStringLiteral)
						{
							rhsType = IT::STR;
						}
						else if (check(rhs, typeNumbLiteral))
						{
							rhsType = IT::INT;
						}
						else if (check(rhs, typeIdentificator))
						{
							std::string rhsId = rhs;
							if (rhsId.length() > ID_MAXSIZE) rhsId = rhsId.substr(0, ID_MAXSIZE);
							int rhsIdx = IT::IsId(idtable, rhsId);
							if (rhsIdx != TI_NULLIDX)
								rhsType = IT::GetEntry(idtable, rhsIdx).iddatatype;
							else
								rhsTypeKnown = false;
						}
						else
						{
							rhsTypeKnown = false;
						}

						if (rhsTypeKnown && rhsType != declaredEnt.iddatatype)
						{
							throw ERROR_THROW_IN(121, words[i].line, words[i].col);
						}
					}
				}

				LT::Add(lextable, { LEX_ID, words[i].line, idx });
			}

			else if (lex.front() == '\'' && lex.back() == '\'')
			{
				std::string val = lex.substr(1, lex.length() - 2);

				
				size_t charCount = 0;
				for (size_t k = 0; k < val.length(); )
				{
					if ((unsigned char)val[k] < 128) k += 1;      
					else if ((unsigned char)val[k] < 224) k += 2; 
					else if ((unsigned char)val[k] < 240) k += 3;
					else k += 4;
					charCount++;
				}

				
				if (charCount > 255 || val.length() >= TI_STR_MAXSIZE)
				{
					throw ERROR_THROW_IN(123, words[i].line, words[i].col);
				}

				std::string litName = "L" + std::to_string(literalCounter++);

				IT::Entry ent;
				ent.id = litName;
				ent.iddatatype = IT::STR;
				ent.idtype = IT::L;
				ent.idxfirstLE = lextable.size;
				ent.value.vstr.len = (char)val.length();

			
				memset(ent.value.vstr.str, 0, TI_STR_MAXSIZE);
				strncpy(ent.value.vstr.str, val.c_str(), TI_STR_MAXSIZE - 1);

				IT::Add(idtable, ent);
				int idx = idtable.size - 1;

				LT::Add(lextable, { LEX_LITERAL, words[i].line, idx });
				}


			else if (check(lex, typeNumbLiteral))
			{
				std::string litName = "L" + std::to_string(literalCounter++);

				IT::Entry ent;
				ent.id = litName;
				ent.iddatatype = IT::INT;
				ent.idtype = IT::L;
				ent.idxfirstLE = lextable.size;

				try
				{
					long long val = std::stoll(lex);
					if (val < -2147483648LL || val > 2147483647LL)
					{
						throw ERROR_THROW_IN(123, words[i].line, words[i].col);
					}
					ent.value.vint = static_cast<int>(val);
				}
				catch (const std::out_of_range&)
				{
					throw ERROR_THROW_IN(123, words[i].line, words[i].col);
				}
				catch (const std::invalid_argument&)
				{
					throw ERROR_THROW_IN(120, words[i].line, words[i].col);
				}

				IT::Add(idtable, ent);
				int idx = idtable.size - 1;

				LT::Add(lextable, { LEX_LITERAL, words[i].line, idx });
			}
			else
			{
				throw ERROR_THROW_IN(120, words[i].line, words[i].col);
			}
		}


		std::cout << "\nТАБЛИЦА ЛЕКСЕМ" << std::endl;
		if (fout.is_open()) fout << "ТАБЛИЦА ЛЕКСЕМ" << std::endl;

		int currLine = -1;
		for (int i = 0; i < lextable.size; i++)
		{
			if (lextable.table[i].sn != currLine)
			{
				currLine = lextable.table[i].sn;

				std::cout << "\n" << std::setw(2) << std::setfill('0') << currLine << " ";
				if (fout.is_open())
					fout << (i == 0 ? "" : "\n") << std::setw(2) << std::setfill('0') << currLine << " ";
			}

			std::cout << lextable.table[i].lexema;
			if (fout.is_open()) fout << lextable.table[i].lexema;
		}

		std::cout << "\n\n";
		if (fout.is_open()) fout << "\n\n";

		std::cout << "ТАБЛИЦА ИДЕНТИФИКАТОРОВ" << std::endl;
		if (fout.is_open()) fout << "ТАБЛИЦА ИДЕНТИФИКАТОРОВ" << std::endl;

		for (int i = 0; i < idtable.size; i++)
		{
			IT::Entry ent = IT::GetEntry(idtable, i);

			std::cout << std::setw(2) << std::setfill(' ') << i << ": " << std::setw(10) << ent.id << " | ";
			std::cout << (ent.iddatatype == IT::INT ? "INT" : "STR") << " | ";
			if (ent.idtype == IT::V) std::cout << "V";
			else if (ent.idtype == IT::F) std::cout << "F";
			else if (ent.idtype == IT::P) std::cout << "P";
			else if (ent.idtype == IT::L) std::cout << "L";
			std::cout << " | LT_idx: " << ent.idxfirstLE << " | Val: ";
			if (ent.iddatatype == IT::INT) std::cout << ent.value.vint;
			else std::cout << "\"" << ent.value.vstr.str << "\"";
			std::cout << std::endl;

			if (fout.is_open())
			{
				fout << std::setw(2) << std::setfill(' ') << i << ": " << std::setw(10) << ent.id << " | ";
				fout << (ent.iddatatype == IT::INT ? "INT" : "STR") << " | ";
				if (ent.idtype == IT::V) fout << "V";
				else if (ent.idtype == IT::F) fout << "F";
				else if (ent.idtype == IT::P) fout << "P";
				else if (ent.idtype == IT::L) fout << "L";
				fout << " | LT_idx: " << ent.idxfirstLE << " | Val: ";
				if (ent.iddatatype == IT::INT) fout << ent.value.vint;
				else fout << "\"" << ent.value.vstr.str << "\"";
				fout << std::endl;
			}
		}

		if (fout.is_open()) fout.close();
	}
}