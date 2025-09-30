#pragma once
#include <juce_core/juce_core.h>
#include <juce_product_unlocking/juce_product_unlocking.h>

using juce::String;
using juce::BlowFish;
using juce::MemoryBlock;

struct EncryptionKeys
{
    static String responseKey()
    {
        String s37;  s37 << 'm' << ' ' << 'y' << 'o' << 'u' << ' ';
        String s14;  s14 << ' ' << 'p' << 'e' << 'r';
        String s34;  s34 << ' ';
        String s106;  s106 << 'e' << ' ' << 'n' << 'o' << 't';
        String s53;  s53 << 'y';
        String s73;  s73 << 'n' << 'o' << 't' << ' ';
        String s12;  s12 << ' ' << 'y';
        String s62;  s62 << 't' << ' ' << 'i' << 's' << ' ';
        String s35;  s35 << 't' << 'h' << 'e' << ' ' << 'I';
        String s52;  s52 << 'a' << 'm' << ' ' << 'i' << 'n' << ' ';
        String s23;  s23 << 'm' << ' ';
        String s21;  s21 << 't' << 'h' << 'e' << ' ' << 'I' << ' ';
        String s63;  s63 << 't' << 'h' << 'e';
        String s84;  s84 << 'p' << 'r' << 'i';
        String s48;  s48 << 'i' << 'n' << 'd' << 'w';
        String s65;  s65 << 'a' << 'm' << ' ' << 't' << 'h' << 'a';
        String s31;  s31 << ' ' << 'y' << 'o' << 'u' << ' ' << 'a';
        String s26;  s26 << 'i' << 's';
        String s102;  s102 << 'd' << ';' << ' ' << 'y' << 'o' << 'u';
        String s0;  s0 << 'T';
        String s56;  s56 << ' ' << 'i' << 's' << ' ' << 't' << 'h';
        String s61;  s61 << 'o' << 'r' << 'n' << ',' << ' ' << 'i';
        String s99;  s99 << 'e' << ' ' << 'w' << 'i';
        String s20;  s20 << ',' << ' ';
        String s2;  s2 << 'e' << ' ' << 'I' << ' ';
        String s96;  s96 << 'p' << 'a' << 'r' << 't' << 'u';
        String s44;  s44 << 'o' << 'r' << 's' << 'h';
        String s55;  s55 << 't';
        String s3;  s3 << 'a' << 'm' << ' ' << 'i';
        String s67;  s67 << ' ' << 'w' << 'i' << 'l' << 'l';
        String s39;  s39 << 'r' << 'e';
        String s114;  s114 << 'm';
        String s38;  s38 << 'a';
        String s6;  s6 << 'u' << 'm' << ' ';
        String s88;  s88 << 't' << ' ' << 'I' << ' ' << 'a' << 'm';
        String s57;  s57 << 'e' << ' ' << 'I' << ' ' << 'a';
        String s4;  s4 << 's' << ' ';
        String s86;  s86 << 'o';
        String s98;  s98 << 't' << 'i' << 'm';
        String s69;  s69 << 'i' << 'e' << ',' << ' ' << 'y' << 'o';
        String s107;  s107 << ' ';
        String s30;  s30 << 's' << 'i' << 'o' << 'n' << ',';
        String s94;  s94 << ' ' << 'i';
        String s13;  s13 << 'o' << 'u';
        String s100;  s100 << 'l';
        String s45;  s45 << 'i';
        String s77;  s77 << ' ';
        String s49;  s49 << 'e' << 'l';
        String s76;  s76 << 'm' << '.';
        String s103;  s103 << ' ' << 't' << 'h' << 'e' << ' ' << 'A';
        String s42;  s42 << 't' << 'o' << ' ';
        String s90;  s90 << 'i' << 'm' << 'e' << ' ';
        String s113;  s113 << 'a';
        String s78;  s78 << 'W' << 'i' << 't' << 'h' << ' ' << 't';
        String s9;  s9 << ' ' << 'a' << 'l' << 'l' << ' ';
        String s60;  s60 << 's' << ' ' << 'b';
        String s36;  s36 << ' ' << 'a';
        String s66;  s66 << 't';
        String s68;  s68 << ' ' << 'd';
        String s75;  s75 << 'I' << ' ' << 'a';
        String s8;  s8 << 'o' << 'f';
        String s79;  s79 << 'h' << 'e' << ' ' << 'a' << 'r';
        String s74;  s74 << 't' << 'h' << 'a' << 't' << ' ';
        String s33;  s33 << ' ' << 'n' << 'o' << 't';
        String s29;  s29 << 'l' << 'u';
        String s70;  s70 << 'u';
        String s93;  s93 << 'w' << 'i' << 't' << 'h';
        String s97;  s97 << 'r' << 'e' << ' ';
        String s82;  s82 << ' ';
        String s89;  s89 << ',' << ' ' << 't';
        String s19;  s19 << 'u' << 'n' << 'd';
        String s15;  s15 << 'c' << 'e' << 'i' << 'v';
        String s101;  s101 << 'l' << ' ' << 'e' << 'n';
        String s22;  s22 << 'a';
        String s10;  s10 << 't' << 'h';
        String s105;  s105 << 't' << 'e' << ' ' << 'a' << 'r';
        String s109;  s109 << 'i' << 'm';
        String s92;  s92 << 'g' << 'a' << 'n' << ',' << ' ';
        String s50;  s50 << 'l' << 'i' << 'n' << 'g' << ' ';
        String s112;  s112 << 'e' << 'p' << 't' << ' ' << 'I' << ' ';
        String s25;  s25 << 'e' << 'l' << 'f' << ' ';
        String s27;  s27 << ' ' << 'a' << 'n' << ' ';
        String s46;  s46 << 'p' << ' ' << 't';
        String s91;  s91 << 'b' << 'e';
        String s40;  s40 << ' ' << 'p' << 'r' << 'i' << 'o' << 'r';
        String s5;   s5  << 's';
        String s51;  s51 << 'I' << ' ';
        String s24;  s24 << 'i' << 't' << 's';
        String s58;  s58 << 'm' << ' ' << 't' << 'h';
        String s28;  s28 << 'i' << 'l';
        String s1;  s1 << 'h';
        String s59;  s59 << 'a' << 't' << ' ' << 'i';
        String s110;  s110 << 'a' << 'r' << 'y' << ' ';
        String s32;  s32 << 'r' << 'e';
        String s95;  s95 << 't' << 's' << ' ' << 'd' << 'e';
        String s64;  s64 << ' ' << 'I' << ' ';
        String s80;  s80 << 'r' << 'i' << 'v' << 'a' << 'l';
        String s41;  s41 << ' ';
        String s111;  s111 << 'c' << 'o' << 'n' << 'c';
        String s87;  s87 << 'n' << 'c' << 'e' << 'p';
        String s115;  s115 << '.';
        String s81;  s81 << ' ' << 'o' << 'f';
        String s47;  s47 << 'h' << 'e' << ' ';
        String s72;  s72 << 'r' << 'e' << ' ';
        String s16;  s16 << 'e' << ',' << ' ' << 'i';
        String s17;  s17 << 't' << 's' << ' ' << 't' << 'i';
        String s104;  s104 << 'b' << 's' << 'o' << 'l' << 'u';
        String s43;  s43 << 'i' << 't' << '.' << ' ' << 'W';
        String s18;  s18 << 'm' << 'e' << '-' << 'b' << 'o';
        String s108;  s108 << 'p' << 'r';
        String s54;  s54 << 'o' << 'u' << ',' << ' ' << 'i';
        String s85;  s85 << 'm' << 'a' << 'r' << 'y' << ' ' << 'c';
        String s71;  s71 << ' ' << 'a';
        String s11;  s11 << 'a' << 't';
        String s7;  s7 << 't' << 'o' << 't' << 'a' << 'l' << ' ';

        String result = (((((s0 + (s1 + (s2 + s3))) + (s4 + (s5 + (s6 + (s7 + s8))))) + (((s9 + (s10 + s11)) + ((s12 + s13) + (s14 + (s15 + (s16 + s17))))) + ((s18 + (s19 + (s20 + (s21 + s22)))) + ((s23 + (s24 + s25)) + (s26 + (s27 + s28)))))) + (((s29 + s30) + (s31 + (s32 + (s33 + s34)))) + (((s35 + (s36 + s37)) + (s38 + (s39 + (s40 + s41)))) + ((s42 + (s43 + s44)) + (s45 + (s46 + s47)))))) + ((((s48 + (s49 + (s50 + (s51 + s52)))) + ((s53 + (s54 + (s55 + (s56 + s57)))) + (s58 + (s59 + (s60 + (s61 + s62)))))) + (((s63 + (s64 + (s65 + s66))) + (s67 + (s68 + (s69 + (s70 + s71))))) + ((s72 + s73) + ((s74 + s75) + (s76 + (s77 + (s78 + s79))))))) + ((((s80 + (s81 + s82) + ((s84 + s85) + (s86 + (s87 + (s88 + (s89 + s90)))))) + ((s91 + (s92 + (s93 + (s94 + s95)))) + ((s96 + (s97 + s98)) + (s99 + (s100 + s101))))) + (((s102 + s103) + (s104 + (s105 + (s106 + (s107 + s108))))) + ((s109 + (s110 + s111)) + (s112 + (s113 + (s114 + s115)))))))));

        jassert (result == "The I am is sum total of all that you perceive, its time-bound, the I am itself is an illusion, you are not the I am you are prior to it. Worship the indwelling I am in you, it is the I am that is born, it is the I am that will die, you are not that I am. With the arrival of primary concept I am, time began, with its departure time will end; you the Absolute are not primary concept I am.");
        return result;
    }

    static String passwordSerialKey()
    {
        String s70;  s70 << 'd' << ' ';
        String s65;  s65 << ' ';
        String s4;  s4 << 'n';
        String s69;  s69 << 'a' << 'n';
        String s41;  s41 << 'd' << 'e' << 'a' << 't' << 'h' << '.';
        String s6;  s6 << 'n' << 'o' << 'w' << 'l';
        String s13;  s13 << 's';
        String s19;  s19 << 't' << 'h' << 'e' << ' ';
        String s78;  s78 << 's';
        String s67;  s67 << 'o' << ' ' << 'w' << 'a' << 's' << ',';
        String s35;  s35 << 's' << 'u';
        String s112;  s112 << 'e' << ' ' << 'o';
        String s62;  s62 << 's';
        String s101;  s101 << 'u' << 't' << ' ' << 't';
        String s26;  s26 << 't' << 'o' << ' ' << 'i' << 't' << '.';
        String s40;  s40 << 'n' << 'g' << ' ' << 'o' << 'r' << ' ';
        String s28;  s28 << ' ' << 's';
        String s24;  s24 << 'e';
        String s45;  s45 << 's' << ' ' << 'I';
        String s3;  s3 << ' ' << 'i';
        String s47;  s47 << 'w' << 'a' << 's' << ' ' << 'n';
        String s22;  s22 << 'r' << ' ' << 'd';
        String s46;  s46 << ' ';
        String s95;  s95 << 'o' << 't' << ' ' << 'l' << 'i' << 'k';
        String s68;  s68 << ' ' << 'i' << 's' << ',' << ' ';
        String s33;  s33 << 'u' << 'n' << 'd' << 'e' << 'r';
        String s48;  s48 << 'o' << 't';
        String s104;  s104 << 'n';
        String s51;  s51 << 'd' << ' ' << 'I' << ' ';
        String s39;  s39 << 'i';
        String s88;  s88 << 'c' << 'e' << 'p' << 't';
        String s7;  s7 << 'e' << 'd' << 'g' << 'e' << ' ' << 'I';
        String s36;  s36 << 'f';
        String s79;  s79 << 'a' << 'y' << ' ' << 'I';
        String s61;  s61 << ' ' << 'I' << 't' << ' ' << 'i';
        String s107;  s107 << 's' << 'c' << 'e' << 'r' << 'n' << 's';
        String s93;  s93 << ' ';
        String s103;  s103 << 'o';
        String s75;  s75 << 'e' << 'r' << '.' << ' ' << 'W';
        String s9;  s9 << 'i' << 's';
        String s73;  s73 << 'b' << 'e';
        String s82;  s82 << 't';
        String s74;  s74 << ' ' << 'f' << 'o' << 'r' << 'e' << 'v';
        String s118;  s118 << '.';
        String s54;  s54 << 'n' << 'o' << 't' << ' ' << 'b' << 'e';
        String s16;  s16 << 'r' << 'e' << 'l' << 'i';
        String s99;  s99 << ' ' << 'I' << ' ';
        String s59;  s59 << 't' << ' ' << 'I' << ' ';
        String s2;  s2 << 'd' << 'e';
        String s52;  s52 << 'w';
        String s38;  s38 << 'r';
        String s77;  s77 << 'o' << 'u' << ' ';
        String s108;  s108 << ' ' << 't';
        String s87;  s87 << 'o' << 'n';
        String s66;  s66 << 'w' << 'h';
        String s49;  s49 << ' ' << 'a';
        String s18;  s18 << 'G' << 'i' << 'v' << 'e' << ' ';
        String s102;  s102 << 'h' << 'e' << ' ';
        String s29;  s29 << 'o' << ' ' << 'y' << 'o' << 'u' << ' ';
        String s15;  s15 << 'e' << ' ';
        String s72;  s72 << ' ';
        String s43;  s43 << 'h' << 'o' << ' ' << 's' << 'a';
        String s53;  s53 << 'i' << 'l' << 'l' << ' ';
        String s116;  s116 << 'm' << ' ' << 'w' << 'a' << 's';
        String s14;  s14 << ' ' << 't' << 'r' << 'u';
        String s58;  s58 << 's' << 'e' << 'n';
        String s20;  s20 << 'h' << 'i' << 'g' << 'h' << 'e' << 's';
        String s113;  s113 << 'f' << ' ' << 't' << 'h' << 'e';
        String s109;  s109 << 'h';
        String s56;  s56 << 't' << 'h';
        String s27;  s27 << ' ' << 'D' << 'o' << 'i' << 'n' << 'g';
        String s105;  s105 << 'e' << ' ' << 't' << 'h' << 'a' << 't';
        String s100;  s100 << 'a' << 'm' << ',' << ' ' << 'b';
        String s50;  s50 << 'n';
        String s63;  s63 << ' ' << 't';
        String s12;  s12 << 'e';
        String s71;  s71 << 'w' << 'i' << 'l' << 'l';
        String s31;  s31 << 'l' << 'l' << ' ' << 'n';
        String s96;  s96 << 'e' << ' ' << 't' << 'h' << 'e';
        String s64;  s64 << 'h' << 'e' << ' ' << 'o' << 'n' << 'e';
        String s34;  s34 << 'g' << 'o' << ' ';
        String s86;  s86 << ' ' << 't' << 'o' << ' ' << 'c';
        String s5;  s5 << ' ' << 'k';
        String s37;  s37 << 'f' << 'e';
        String s98;  s98 << 'e' << 's' << 'e' << 'n' << 't';
        String s21;  s21 << 't' << ' ' << 'h' << 'o' << 'n' << 'o';
        String s94;  s94 << 'm' << 'e' << 'a' << 'n' << ' ' << 'n';
        String s57;  s57 << 'e' << ' ' << 'p' << 'r' << 'e';
        String s91;  s91 << ' ' << 'a' << 'c' << 't' << 'u' << 'a';
        String s81;  s81 << 'w' << 'a' << 's' << ' ' << 'n' << 'o';
        String s0;  s0 << 'T' << 'o';
        String s92;  s92 << 'l' << 'l' << 'y';
        String s106;  s106 << ' ' << 'd' << 'i';
        String s42;  s42 << ' ' << 'W';
        String s30;  s30 << 'w' << 'i';
        String s8;  s8 << ' ' << 'a' << 'm' << ' ';
        String s83;  s83 << ' ' << 'p' << 'r' << 'i';
        String s1;  s1 << ' ' << 'a' << 'b' << 'i';
        String s11;  s11 << 'o' << 'n';
        String s84;  s84 << 'o';
        String s89;  s89 << 'i' << 'o' << 'n';
        String s17;  s17 << 'g' << 'i' << 'o' << 'n' << '.' << ' ';
        String s80;  s80 << ' ';
        String s117;  s117 << ' ' << 't' << 'h' << 'e' << 'r' << 'e';
        String s85;  s85 << 'r';
        String s32;  s32 << 'o' << 't' << ' ';
        String s23;  s23 << 'u';
        String s60;  s60 << 'a' << 'm' << '?';
        String s111;  s111 << 's' << 'e' << 'n' << 'c';
        String s115;  s115 << 'n' << 't' << ' ' << 'I' << ' ' << 'a';
        String s25;  s25 << ' ';
        String s90;  s90 << ' ' << 'y' << 'o' << 'u';
        String s114;  s114 << ' ' << 'p' << 'r' << 'e' << 's' << 'e';
        String s76;  s76 << 'h' << 'e' << 'n' << ' ' << 'y';
        String s44;  s44 << 'y';
        String s10;  s10 << ' ';
        String s97;  s97 << ' ' << 'p' << 'r';
        String s110;  s110 << 'e' << ' ' << 'a' << 'b';
        String s55;  s55 << ' ' << 'l' << 'i' << 'k' << 'e' << ' ';

        String result = (((((s0 + s1) + ((s2 + (s3 + s4)) + (s5 + (s6 + s7)))) + (((s8 + (s9 + s10)) + (s11 + (s12 + s13))) + ((s14 + (s15 + (s16 + s17))) + (s18 + (s19 + (s20 + (s21 + s22))))))) + (((s23 + s24) + (s25 + (s26 + (s27 + (s28 + s29))))) + ((s30 + (s31 + (s32 + s33))) + ((s34 + (s35 + s36)) + (s37 + (s38 + s39)))))) + (((((s40 + (s41 + s42)) + ((s43 + s44) + ((s45 + s46) + (s47 + (s48 + (s49 + s50)))))) + ((s51 + (s52 + (s53 + s54))) + (s55 + (s56 + (s57 + (s58 + s59)))))) + ((s60 + (s61 + (s62 + (s63 + s64)))) + ((s65 + (s66 + (s67 + (s68 + s69)))) + (s70 + (s71 + (s72 + (s73 + s74))))))) + ((((s75 + (s76 + s77)) + (s78 + (s79 + (s80 + (s81 + s82))))) + ((s83 + (s84 + (s85 + s86))) + ((s87 + s88) + (s89 + (s90 + (s91 + (s92 + s93))))))) + ((((s94 + (s95 + s96)) + (s97 + (s98 + s99))) + ((s100 + s101) + (s102 + (s103 + (s104 + (s105 + s106)))))) + ((s107 + (s108 + (s109 + (s110 + s111)))) + ((s112 + (s113 + s114)) + (s115 + (s116 + (s117 + s118)))))))) + " End of Line");

        jassert (result == "To abide in knowledge I am is ones true religion. Give the highest honor due to it. Doing so you will not undergo suffering or death. Who says I was not and I will not be like the present I am? It is the one who was, is, and will be forever. When you say I was not prior to conception you actually mean not like the present I am, but the one that discerns the absence of the present I am was there. End of Line");
        return result;
    }

    static String offlineMachineIDKey()
    {
        String s43;  s43 << 't' << ' ' << 'f' << 'o' << 'r';
        String s48;  s48 << ' ' << 't' << 'h' << 'i';
        String s6;  s6 << 'w';
        String s37;  s37 << 'o' << 'l' << 'u' << 't' << 'e';
        String s23;  s23 << ' ' << 'w' << 'h' << 'i' << 'c';
        String s65;  s65 << 't' << ' ' << 's' << 'h' << 'a' << 'p';
        String s11;  s11 << 'o' << 'u' << 't' << ',';
        String s7;  s7 << ' ' << 't' << 'h' << 'i' << 's' << ' ';
        String s57;  s57 << ',' << ' ' << 'w' << 'h';
        String s39;  s39 << 's' << 's' << ',' << ' ';
        String s0;  s0 << 'Y';
        String s22;  s22 << 'i' << 'n' << 'g' << ' ' << 'b' << 'y';
        String s34;  s34 << 't' << 'o' << ' ' << 'y';
        String s50;  s50 << 'k' << 'n';
        String s55;  s55 << ' ' << 'a';
        String s56;  s56 << 'm';
        String s21;  s21 << 'h';
        String s44;  s44 << 'm' << ' ' << 'o' << 'r';
        String s9;  s9 << 'a' << 'm' << 'e' << ' ';
        String s69;  s69 << '.';
        String s19;  s19 << 'l' << 'y' << ' ';
        String s58;  s58 << 'i' << 'c';
        String s26;  s26 << ' ' << 'u' << 'n' << 'r' << 'a';
        String s16;  s16 << 'e';
        String s46;  s46 << 'e' << ',' << ' ' << 'c' << 'a';
        String s51;  s51 << 'o';
        String s24;  s24 << 'h' << ' ' << 'y' << 'o';
        String s41;  s41 << 'i' << 's' << ' ' << 'w' << 'i';
        String s68;  s68 << ' ' << 'f' << 'o' << 'r' << 'm';
        String s64;  s64 << 'u';
        String s5;  s5 << 'w' << ' ' << 'h' << 'o';
        String s15;  s15 << 'h';
        String s61;  s61 << 'o' << ' ' << 'w' << 'i';
        String s38;  s38 << 'n' << 'e';
        String s40;  s40 << 'w' << 'h' << 'i' << 'c' << 'h' << ' ';
        String s17;  s17 << ' ' << 'o';
        String s1;  s1 << 'o';
        String s36;  s36 << 'r' << ' ' << 'A' << 'b' << 's';
        String s35;  s35 << 'o' << 'u';
        String s8;  s8 << 'I' << ' ' << 'a' << 'm' << ' ' << 'c';
        String s12;  s12 << ' ' << 'a' << 's';
        String s47;  s47 << 'm' << 'e';
        String s49;  s49 << 's' << ' ';
        String s30;  s30 << ' ' << 'm' << 'y';
        String s10;  s10 << 'a' << 'b';
        String s27;  s27 << 'v' << 'e' << 'l' << ' ';
        String s67;  s67 << 'n' << 'd';
        String s3;  s3 << 's';
        String s20;  s20 << 't';
        String s66;  s66 << 'e' << ' ' << 'a';
        String s13;  s13 << ' ' << 'i' << 't' << ' ' << 'i';
        String s62;  s62 << 't';
        String s2;  s2 << 'u' << ' ' << 'm' << 'u';
        String s14;  s14 << 's' << ' ' << 't';
        String s59;  s59 << 'h' << ' ' << 'i' << 's' << ' ';
        String s4;  s4 << 't' << ' ' << 'k' << 'n' << 'o';
        String s60;  s60 << 'a' << 'l' << 's';
        String s31;  s31 << 's' << 't' << 'e';
        String s45;  s45 << ' ' << 's' << 'h' << 'a' << 'p';
        String s28;  s28 << 'a' << 'l' << 'l';
        String s52;  s52 << 'w' << 'l';
        String s33;  s33 << 'n';
        String s54;  s54 << 'd' << 'g' << 'e' << ' ' << 'I';
        String s32;  s32 << 'r' << 'y' << '.' << ' ' << 'O';
        String s25;  s25 << 'u' << ' ' << 'c' << 'a' << 'n';
        String s42;  s42 << 't' << 'h' << 'o' << 'u';
        String s18;  s18 << 'n';
        String s63;  s63 << 'h' << 'o';
        String s53;  s53 << 'e';

        String result = (((((s0 + (s1 + (s2 + s3))) + ((s4 + (s5 + s6)) + (s7 + (s8 + s9)))) + ((s10 + s11) + ((s12 + s13) + (s14 + (s15 + (s16 + s17)))))) + ((s18 + (s19 + (s20 + (s21 + s22)))) + ((s23 + (s24 + (s25 + (s26 + s27)))) + (s28 + s30) + (s31 + (s32 + s33)))))) + (((s34 + (s35 + (s36 + s37))) + ((s38 + (s39 + s40)) + (s41 + (s42 + (s43 + (s44 + s45)))))) + (((s46 + (s47 + (s48 + s49))) + ((s50 + s51) + (s52 + (s53 + (s54 + s55))))) + ((s56 + (s57 + (s58 + (s59 + s60)))) + ((s61 + (s62 + s63)) + ((s64 + (s65 + s66)) + (s67 + (s68 + s69)))))));

        jassert (result == "You must know how this I am came about, as it is the only thing by which you can unravel all mystery. Onto your Absoluteness, which is without form or shape, came this knowledge I am, which is also without shape and form.");
        return result;
    }

    static String offlineResponseKey()
    {
        String s5;  s5 << 'o' << 'n';
        String s7;  s7 << 'h' << 'n';
        String s26;  s26 << 'b' << 'o' << 'd' << 'y' << ' ';
        String s21;  s21 << 's' << ':' << ' ';
        String s23;  s23 << 'r' << 'e' << ' ';
        String s38;  s38 << 'h';
        String s36;  s36 << 's' << ' ' << 'n' << 'o' << 't' << ' ';
        String s47;  s47 << 'h' << 'a' << 't';
        String s50;  s50 << 'u' << 'l' << 'd' << ' ' << 's' << 'i';
        String s61;  s61 << 'n';
        String s45;  s45 << 'c' << 'a' << 't' << 'i' << 'o' << 'n';
        String s14;  s14 << 's' << ' ' << 'o' << 'n' << 'l';
        String s34;  s34 << 'o' << 'r' << 'd' << 's' << '.' << ' ';
        String s20;  s20 << 'n' << ' ' << 'i';
        String s12;  s12 << 'e' << ' ' << 'G' << 'u' << 'r' << 'u';
        String s51;  s51 << 't' << ' ' << 'f';
        String s57;  s57 << '.' << ' ' << 'I' << 't' << ' ';
        String s41;  s41 << 'b' << 'o' << 'd';
        String s28;  s28 << 'u' << 't' << ' ';
        String s74;  s74 << 'l';
        String s69;  s69 << 'g' << ' ' << 'o';
        String s49;  s49 << 's' << 'h' << 'o';
        String s68;  s68 << 't' << 'a' << 't' << 'i' << 'n';
        String s37;  s37 << 'w' << 'i' << 't';
        String s31;  s31 << 'e' << ' ' << 'I' << ' ' << 'a' << 'm';
        String s8;  s8 << 'i' << 'q';
        String s39;  s39 << ' ' << 't';
        String s3;  s3 << ' ';
        String s44;  s44 << 'n' << 't' << 'i' << 'f' << 'i';
        String s55;  s55 << 'a' << 't' << 'i';
        String s32;  s32 << ' ' << 'w' << 'i' << 't' << 'h' << 'o';
        String s35;  s35 << 'I' << 't' << ' ' << 'i';
        String s30;  s30 << ' ' << 't' << 'h';
        String s66;  s66 << 's' << ' ' << 'm' << 'e' << 'd';
        String s46;  s46 << ' ' << 't';
        String s54;  s54 << 'd' << 'i' << 't';
        String s16;  s16 << 'i' << 'n';
        String s52;  s52 << 'o';
        String s10;  s10 << 'a' << 'n' << 'd' << ' ' << 't';
        String s17;  s17 << 'i' << 't' << 'i' << 'a';
        String s67;  s67 << 'i';
        String s22;  s22 << 'y' << 'o' << 'u' << ' ' << 'a';
        String s19;  s19 << 'o';
        String s24;  s24 << 'n' << 'o' << 't' << ' ';
        String s42;  s42 << 'y' << ' ' << 'i' << 'd';
        String s48;  s48 << ' ' << 'y' << 'o' << 'u' << ' ';
        String s70;  s70 << 'n' << ' ';
        String s6;  s6 << 'l' << 'y' << ' ' << 't' << 'e' << 'c';
        String s43;  s43 << 'e';
        String s63;  s63 << 'd' << 'g' << 'e' << ' ';
        String s72;  s72 << 't' << 's';
        String s58;  s58 << 'i';
        String s59;  s59 << 's' << ' ' << 't';
        String s9;  s9 << 'u' << 'e' << ' ';
        String s65;  s65 << 'h' << 'a' << 't' << ' ' << 'i';
        String s0;  s0 << 'C';
        String s27;  s27 << 'b';
        String s11;  s11 << 'h';
        String s15;  s15 << 'y' << ' ';
        String s73;  s73 << 'e';
        String s40;  s40 << 'h' << 'e' << ' ';
        String s56;  s56 << 'o' << 'n';
        String s33;  s33 << 'u' << 't' << ' ' << 'w';
        String s75;  s75 << 'f' << '.';
        String s1;  s1 << 'o' << 'n' << 'v' << 'i' << 'c' << 't';
        String s60;  s60 << 'h' << 'e' << ' ' << 'k';
        String s64;  s64 << 'I' << ' ' << 'a' << 'm' << ' ' << 't';
        String s62;  s62 << 'o' << 'w' << 'l' << 'e';
        String s53;  s53 << 'r' << ' ' << 'm' << 'e';
        String s18;  s18 << 't' << 'i';
        String s2;  s2 << 'i' << 'o' << 'n' << ' ' << 'i' << 's';
        String s29;  s29 << 'o' << 'n' << 'l' << 'y';
        String s71;  s71 << 'i';

        String result = "Ideally, " + (((((s0 + (s1 + (s2 + s3))) + s5 + s6 + (s7 + (s8 + (s9 + (s10 + s11)))))) + ((s12 + (s14 + (s15 + (s16 + s17)))) + ((s18 + (s19 + s20)) + ((s21 + (s22 + s23)) + (s24 + (s26 + (s27 + s28))))))) + (((s29 + (s30 + s31)) + ((s32 + s33) + (s34 + (s35 + (s36 + (s37 + s38)))))) + ((s39 + (s40 + (s41 + (s42 + s43)))) + (s44 + (s45 + (s46 + (s47 + s48))))))) + (((s49 + (s50 + s51)) + ((s52 + (s53 + s54)) + (s55 + (s56 + (s57 + s58))))) + (((s59 + (s60 + s61)) + (s62 + (s63 + (s64 + (s65 + s66))))) + ((s67 + (s68 + (s69 + (s70 + s71)))) + (s72 + (s73 + (s74 + s75)))))) + " End of quote";

        jassert (result == "Ideally, Conviction is only technique and the Gurus only initiation is: you are not body but only the I am without words. It is not with the body identification that you should sit for meditation. It is the knowledge I am that is meditating on itself. End of quote");
        return result;
    }
    
    String static RegFileEncryptingDecrptingKey()
    {
        String s26;  s26 << 't' << 'h' << 'i';
        String s22;  s22 << ' ' << 'm' << 'u';
        String s23;  s23 << 's' << 't' << ' ' << 'g';
        String s34;  s34 << ' ' << 'a';
        String s20;  s20 << ' ';
        String s9;  s9 << ' ' << 't';
        String s45;  s45 << 's' << 'c';
        String s40;  s40 << 'd' << 'g';
        String s13;  s13 << 'n';
        String s39;  s39 << 'w' << 'l' << 'e';
        String s31;  s31 << 'W' << 'h' << 'e' << 'n' << ' ' << 'k';
        String s2;  s2 << 'e' << ' ' << 'b' << 'o';
        String s51;  s51 << 'w';
        String s5;  s5 << 'd' << 'e' << 'n' << 't' << 'i';
        String s6;  s6 << 't' << 'y' << ' ';
        String s33;  s33 << 'l' << 'e' << 'd' << 'g' << 'e';
        String s29;  s29 << 'g';
        String s35;  s35 << 'b';
        String s50;  s50 << ' ' << 'k' << 'n' << 'o';
        String s19;  s19 << 'e' << 'd' << 'g' << 'e';
        String s27;  s27 << 's' << ' ' << 'k' << 'n' << 'o';
        String s18;  s18 << 'l';
        String s42;  s42 << 'e' << ' ';
        String s30;  s30 << 'e' << '.' << ' ';
        String s44;  s44 << 's' << ' ' << 't' << 'r' << 'a' << 'n';
        String s37;  s37 << 's' << ' ' << 'i' << 'n' << ' ' << 'k';
        String s15;  s15 << 'g' << 'e' << ',' << ' ' << 't' << 'h';
        String s14;  s14 << 'o' << 'w' << 'l' << 'e' << 'd';
        String s11;  s11 << 's' << ' ';
        String s12;  s12 << 'k';
        String s48;  s48 << 'o';
        String s1;  s1 << 'h';
        String s8;  s8 << 'o' << 't' << ' ' << 'g' << 'e' << 't';
        String s3;  s3 << 'd';
        String s25;  s25 << 't' << ' ';
        String s32;  s32 << 'n' << 'o' << 'w';
        String s47;  s47 << 'e' << ' ';
        String s38;  s38 << 'n' << 'o';
        String s16;  s16 << 'e' << ' ' << 'k';
        String s46;  s46 << 'e' << 'n' << 'd' << 'e' << 'n' << 'c';
        String s24;  s24 << 'e';
        String s49;  s49 << 'f';
        String s36;  s36 << 'i' << 'd' << 'e';
        String s52;  s52 << 'l' << 'e' << 'd' << 'g' << 'e';
        String s53;  s53 << '.';
        String s17;  s17 << 'n' << 'o' << 'w';
        String s28;  s28 << 'w' << 'l' << 'e' << 'd';
        String s21;  s21 << 'I';
        String s10;  s10 << 'h' << 'i';
        String s0;  s0 << 'T';
        String s43;  s43 << 'i';
        String s7;  s7 << 'c' << 'a' << 'n' << 'n';
        String s4;  s4 << 'y' << ' ' << 'i';
        String s41;  s41 << 'e' << ' ' << 't' << 'h' << 'e' << 'r';

        String result = ((((s0 + (s1 + (s2 + (s3 + s4)))) + (s5 + (s6 + (s7 + (s8 + s9))))) + ((s10 + (s11 + s12)) + ((s13 + (s14 + s15)) + (s16 + (s17 + s18))))) + ((((s19 + (s20 + (s21 + s22))) + ((s23 + s24) + (s25 + (s26 + (s27 + s28))))) + ((s29 + s30) + ((s31 + s32) + (s33 + (s34 + (s35 + s36)))))) + (((s37 + (s38 + s39)) + (s40 + (s41 + (s42 + s43)))) + ((s44 + (s45 + s46)) + ((s47 + s48) + (s49 + (s50 + (s51 + (s52 + s53)))))))) + " Eternal Affinity");

        jassert (result == "The body identity cannot get this knowledge, the knowledge I must get this knowledge. When knowledge abides in knowledge there is transcendence of knowledge. Eternal Affinity");
        return result;
    }

}; // struct EncryptionKeys

namespace Encryption
{

inline BlowFish createBlowFish(const String& key)
{
    return BlowFish(key.toUTF8(), (int) key.getNumBytesAsUTF8());
}

inline String encrypt(const String& key, const String& textToEncrypt)
{
    MemoryBlock memoryBlock;

    auto text = String::toHexString(textToEncrypt.toUTF8(),
                                    (int) textToEncrypt.getNumBytesAsUTF8());
    memoryBlock.loadFromHexString(text);

    createBlowFish(key).encrypt(memoryBlock);

    return memoryBlock.toBase64Encoding();
}

inline String decrypt(const String& key, const String& textToDecrypt)
{
    MemoryBlock memoryBlock;
    memoryBlock.fromBase64Encoding(textToDecrypt);

    auto size = createBlowFish(key).decrypt(memoryBlock.getData(), memoryBlock.getSize());

    if (size >= 0)
    {
        auto const *data = memoryBlock.getData();
        return String::fromUTF8 ((const char*)data, size);
    }

    return "";
}

} //namespace Encryption

namespace SerialNumbers
{

inline bool checkResponse(const String& userName, const String& password, const String& machineID, const String& response)
{
    if (userName.isEmpty() || password.isEmpty() || machineID.isEmpty() || response.isEmpty())
        return false;

    auto decrypted = Encryption::decrypt(EncryptionKeys::responseKey(), response);

    return decrypted.contains(machineID) && decrypted.contains(userName) && decrypted.contains(password);
}

}//namespace SerialNumbers
