namespace Colors
{
    inline Colour grey()                {   return Colour::fromRGB(111, 111, 111);     }
    inline Colour darkGrey()            {   return Colour::fromRGB(80, 80, 80);        }
    inline Colour black()               {   return Colour::fromRGB(50, 50, 50);        }
    inline Colour backgroundWhite()     {   return Colour::fromRGB(240, 240, 240);     }
    inline Colour pureWhite()           {   return Colour::fromRGB(255, 255, 255);     }
    inline Colour red()                 {   return Colour::fromRGB(235, 65, 69);       }
    inline Colour fluid()               {   return Colour::fromRGB(235, 154, 56);      }
    inline Colour transparent()         {   return Colour::fromRGBA(0, 0, 0, 0);       }
    inline Colour hoveredLink()         {   return Colour::fromRGB(210, 173, 235);     }
    inline Colour hoveredKey()          {   return Colour::fromRGB(240, 211, 177);     }
    inline Colour link()                {   return hoveredKey();                       }
    inline Colour keyColourGrey()       {   return Colour::fromRGB(219, 219, 219);     }
    inline Colour selectedKey()         {   return Colour::fromRGB(0, 255, 0);         }
    inline Colour yellow()              {   return Colour::fromRGB(251, 167, 66);      }
    inline Colour buttonBackYellow()    {   return Colour::fromRGB(236, 157, 62);      }
    inline Colour buttonOutlineYellow() {   return Colour::fromRGB(252, 198, 146);     }
    inline Colour mappedKey()           {   return yellow();                           }
    inline Colour textBox()             {   return backgroundWhite();                  }
    inline Colour mustard()             {   return Colour::fromRGB(234, 170, 0);       }
    inline Colour titlebarBlack()       {   return Colour::fromRGB(16, 23, 31);        }
    inline Colour jeansBlue()           {   return Colour::fromRGB(16, 122, 158);      }
    inline Colour divider()             {   return Colour::fromRGB(52, 2, 136);        }

    inline Colour isActive(bool isActive) 
    {        

        if (isActive)            
            return red(); //if button is selected

        return grey(); //if button is unselected
    }

    inline Colour chordBoxColors(int index)    
    {       
        switch (index)        
        {
        case -2:  return Colour::fromRGB(111, 111, 111);
        case -1:  return Colour::fromRGB(240, 240, 240);
        case 0:   return Colour::fromRGB(255, 115, 147);
        case 1:   return Colour::fromRGB(138, 218, 150);
        case 2:   return Colour::fromRGB(248, 235, 110);
        case 3:   return Colour::fromRGB(1, 223, 213);
        case 4:   return Colour::fromRGB(79, 181, 255);
        case 5:   return Colour::fromRGB(186, 201, 255);
        case 6:   return Colour::fromRGB(255, 197, 197);
        case 7:   return Colour::fromRGB(192, 159, 245);
        default:  return Colour::fromRGB(240, 240, 240);
        }
    }
} // namespace Colors