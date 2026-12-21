/******************************************************************************
 *	Written by Yilmaz Eyidogan
 *	Modbus application functions
 *	Created date: 2016.02.20
 *******************************************************************************/
#include "modbus_holding_reg.h"

/* Private typedef */
/* Private define */

/* Private macro */
/* Private variables */

/**
 *******************************************************************************
 * @brief       r+w dummy function used if there is no r+w function
 * @param[in]
 * @param[out] application status true
 *******************************************************************************
 */
uint16_t read_dummy_func (uint16_t val)
{
  return val;
}
uint16_t write_dummy_func (uint16_t val)
{
  return val;
}

uint16_t read_adc_val (uint16_t channel)
{
  return (0x1000 + channel); //sample value
}
/**
 *******************************************************************************
 * @brief       modbus holding register list
 *******************************************************************************
 */
const struct struct_modbus_holding_registers st_holding_reg_array[] = {
//44296
    { 4295, read_adc_val, write_dummy_func },
    //44297
    { 4296, read_adc_val, write_dummy_func },
    //44298
    { 4297, read_adc_val, write_dummy_func },
    //44299
    { 4298, read_adc_val, write_dummy_func },
    //44300
    { 4299, read_adc_val, write_dummy_func },
    //44301
    { 4300, read_adc_val, write_dummy_func },
    //44302
    { 4301, read_adc_val, write_dummy_func },
    //44303
    { 4302, read_adc_val, write_dummy_func },
    //44304
    { 4303, read_adc_val, write_dummy_func },
    //44305
    { 4304, read_adc_val, write_dummy_func },
    //44306
    { 4305, read_adc_val, write_dummy_func },
    //44307
    { 4306, read_adc_val, write_dummy_func, },
    //44308
    { 4307, read_adc_val, write_dummy_func, }, };

const uint16_t size_of_holding_register = sizeof(st_holding_reg_array)
    / sizeof(struct struct_modbus_holding_registers);
/* * * END OF FILE * * */
