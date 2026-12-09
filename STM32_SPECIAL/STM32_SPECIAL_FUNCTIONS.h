//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS *////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//##########################################################################################################################//
//                                                                                                                          //
//                                            	STM32   -   STM32 SPECIAL FUNCTIONS                                         //
//                                                                                                                          //
//##########################################################################################################################//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include <stdlib.h>

unsigned char convert_float_to_string_buffer[18]="0";
unsigned char precentage_calculation_data=0;
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//---------------------------------------------------------------------------------------------------***LIST OF FUNCTIONS***//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_CONVERT_FLOAT_TO_STRING(float data,unsigned char bytes_per_integer,unsigned char bytes_per_fraction);
signed long STM32_MAKE_AVERAGE(signed int *data,signed int number_of_data); //Not for FLOAT numbers!
signed int STM32_READ_NUMBER_AS_POSIVE_OR_NEGETIVE(signed int number);		//For signed int only (2 bytes= +/-32768)
void STM32_CALCULATE_PERCENTAGE(unsigned int part,unsigned int total); 		//Return number from 0 to 100
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_CONVERT_FLOAT_TO_STRING(float data,unsigned char bytes_per_integer,unsigned char bytes_per_fraction)
{
    /*
     * Use total for 8 numbers!!!
     * (if integer=4 numbers, than fraction= 4 numbers)
     * (if integer=7 numbers, than fraction= 1 numbers)
     * (if integer=5 numbers, than fraction= 3 numbers)
     *
     * 'bytes_per_integer'  - x.
     * 'bytes_per_fraction' - .x
     */

    /*   To convert string to float use: float=strtof(string,NULL); #include <stdlib.h>   */

    //To understand the actions of this function, we use an example: the inserted 'data' is 1.23. The actions are on this column:
    //                                                                                            |   |
    //                                                                                            |   |
    //                                                                                           \|   |/
    //                                                                                            \   /
    //                                                                                             \ /
    unsigned char bytes_in_use,place=0;
    unsigned long multiply,data_as_int;

    /*Check if the number is positive on negetive*/
    if(data<0.0)
    {
        convert_float_to_string_buffer[place]='-';

        data=data * (-1.0); //Convert the negetive number to positive
    }
    else
    {
        convert_float_to_string_buffer[place]='+';
    }

    /*Convert the fractional number to an integer number*/
    bytes_in_use=bytes_per_fraction;
    multiply=1;
    for(;bytes_in_use>0;bytes_in_use--)
    {
        multiply=multiply*10;
    }
    //printf("\rcalculate multi=%lu",multiply);
    data=data*multiply;    //Convert the fractional number to an integer number                 //'data'= 1.23 * 100 = 123
    //printf("\r%4.2f",data);
    data_as_int=(int)(data+0.5);    //The way to convert FLOAT to INTEGER
    //printf("\r%lu",data_as_int);

    /*The sum of the characters (in our example 3 characters)*/
    bytes_in_use=bytes_per_integer+bytes_per_fraction;  //Make the divider
    multiply=1;
    for(;bytes_in_use>1;bytes_in_use--)
    {
        multiply=multiply*10;
    }                                                                                           //'multiply'= 100
    //printf("\rcalculate div=%lu",multiply);

    /*Save in the string the characters that are integer*/
    place++;
    for(bytes_in_use=0;bytes_in_use<bytes_per_integer;bytes_in_use++)
    {
        convert_float_to_string_buffer[place]=(data_as_int/multiply) + 0x30;                    //123 / 100 = 1.23 but saves '1' only
        place++;

        data_as_int=data_as_int % multiply;                                                     //123 % 100 = 1.23 but takes '23' only

        multiply=multiply/10;                                                                   //'multiply'= 10
    }

    convert_float_to_string_buffer[place]='.';
    place++;

    /*Save in the string the characters that are fractional*/
    for(bytes_in_use=0;bytes_in_use<bytes_per_fraction;bytes_in_use++)
    {                                                                                           //Rount 1:                              Round 2:
        convert_float_to_string_buffer[place]=(data_as_int/multiply) + 0x30;                    //23 / 10 = 2.3 but saves '2' only      3 / 1 = 3, saves '3'
        place++;

        data_as_int=data_as_int % multiply;                                                     //23 % 10 = 2.3 but takes '3' only      (doesn't matter)

        multiply=multiply/10;                                                                   //'multiply'= 1                         (doesn't matter)
    }

     convert_float_to_string_buffer[place]='\0';    //Last byte sign
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
signed long STM32_MAKE_AVERAGE(signed int *data,signed int number_of_data)
{
    unsigned int place=0;
    signed long average=0;

    for(place=0;place<number_of_data;place++)
    {
        //printf("\r%d",data[place]);
        average=average + data[place];
    }

    //printf("\r%ld",average);
    average=average / number_of_data;

    return average;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
signed int STM32_READ_NUMBER_AS_POSIVE_OR_NEGETIVE(signed int number)
{
    if(number>32768)
    {
        number=65536 - number;
        number=0 - number;
    }

    return number;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void STM32_CALCULATE_PERCENTAGE(unsigned int part,unsigned int total)
{
    /*Return number from 0% to 100%*/

    float cal;

    cal=(part * 100.0) / total;
    precentage_calculation_data=(int) cal;
}
