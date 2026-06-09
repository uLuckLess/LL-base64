#include"base64.h"

#include <stdexcept>

namespace details
{
    struct WCONVERSION_ARRAY
    {
        constexpr static wchar_t ARRAY [] = {L'A',L'B',L'C',L'D' ,L'E' ,L'F',L'G',L'H',L'I',L'J',L'K',L'L',L'M',L'N',L'O',L'P',L'Q',L'R',L'S',L'T',L'U',L'V',L'W',L'X',L'Y',L'Z'
                ,L'a',L'b',L'c',L'd',L'e',L'f',L'g',L'h',L'i',L'j',L'k',L'l',L'm',L'n',L'o',L'p',L'q',L'r',L's',L't',L'u',L'v',L'w',L'x',L'y',L'z'
                ,L'0',L'1',L'2',L'3',L'4',L'5',L'6',L'7',L'8',L'9',L'+',L'/'};
    };

    struct U8CONVERSION_ARRAY
    {
        constexpr static char ARRAY [] = { 'A','B','C','D' ,'E' ,'F','G','H','I','J','K','L','M','N','O','P','Q','R','S','T','U','V','W','X','Y','Z'
                ,'a','b','c','d','e','f','g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v','w','x','y','z'
                ,'0','1','2','3','4','5','6','7','8','9','+','/' };
    };

    template <class T>
    struct Base64ConversionTraits;

    template <>
    struct Base64ConversionTraits<char>
    {
        typedef std::string RetType;
        typedef char CharType;
        typedef U8CONVERSION_ARRAY ConversionArry;

        static const CharType EqualSign = '=';
    };

    template <>
    struct Base64ConversionTraits<wchar_t>
    {
        typedef std::wstring RetType;
        typedef wchar_t CharType;
        typedef WCONVERSION_ARRAY ConversionArry;

        static const CharType EqualSign = L'=';
    };

    template <class Sym>
    typename Base64ConversionTraits<Sym>::RetType ConvertToBase64String (const void* from, size_t size)
    {
        typedef Base64ConversionTraits<Sym> Traits;

        Traits::RetType ret;
        ret.reserve ((size + 2) / 3 * 4);

        const std::uint8_t* data = reinterpret_cast<const std::uint8_t*> (from);

        typedef typename Traits::CharType CharType;

        CharType char1 = 0;
        CharType char2 = 0;
        CharType char3 = 0;
        CharType char4 = 0;

        const CharType *converstionArray = &Traits::ConversionArry::ARRAY [0];

        while (1)
        {
            if (size-- == 0)
                break;

            char1 = converstionArray[(*data) >> 2];

            if (size)
            {
                --size;

                const std::uint8_t* pSecondByte = data + 1;
                char2 = converstionArray[(((*data) << 4) | ((*pSecondByte) >> 4)) & 0x3f];

                if (size)
                {
                    --size;

                    const std::uint8_t* pThirdByte = data + 2;

                    char3 = converstionArray[(((*pSecondByte) << 2) | ((*pThirdByte) >> 6)) & 0x3f];
                    char4 = converstionArray[(*pThirdByte) & 0x3f];
                }
                else
                {
                    char3 = converstionArray[((*pSecondByte) << 2) & 0x3f];
                    char4 = Traits::EqualSign;
                }

            }
            else
            {
                char2 = converstionArray[((*data) << 4) & 0x3f];
                char3 = Traits::EqualSign;
                char4 = Traits::EqualSign;
            }

            ret.push_back (char1);
            ret.push_back (char2);
            ret.push_back (char3);
            ret.push_back (char4);

            data += 3;
        }

        return ret;
    }
}


std::string ConvertToBase64StringU8 (const void* from, size_t size)
{
    return details::ConvertToBase64String<char> (from, size);
}


std::wstring ConvertToBase64String (const void* from, size_t size)
{
    return details::ConvertToBase64String<wchar_t> (from, size);
}

void FromBase64String (const std::wstring& from, std::vector<std::uint8_t>& to)
{
    if (from.size () % 4 != 0)
        throw std::runtime_error ("bad base64 string size");

    throw 0;
}