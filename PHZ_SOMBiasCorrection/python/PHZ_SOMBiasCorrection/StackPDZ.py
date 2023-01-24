import sys
import argparse
import ElementsKernel.Logging as log
from shutil import copyfile
import os
from astropy.io import fits
from astropy.table import Table
from astropy.table import Column
import numpy as np
import math

logger = log.getLogger('StackPDZ')

### Define the program option

def defineSpecificProgramOptions():
    parser = argparse.ArgumentParser()
    parser.add_argument('-wd','--workdir', type=str, default='./',
                        help='Absolute path to the workdir seen by the task (default="./")')
    parser.add_argument('-ld','--logdir', type=str, default='logdir',
                        help='Relative path (within workdir) to the logdir (default="logdir")')
    
   
    parser.add_argument('--som_size_x', type=int, default=75,
                        help='Size of the SOM along the X axis (default=75)')  
    parser.add_argument('--som_size_y', type=int, default=150,
                        help='Size of the SOM along the Y axis (default=150)')  
    parser.add_argument('--pdz_size', type=int, default=601,
                        help='Number of sample in the PDZ (default=601)')    
                        
    
    parser.add_argument('--input_catalog_file', type=str, 
                         help='The .fits file containing the data')   
    parser.add_argument('--input_cell_id_col', type=str, default="SOM_CELL", 
                         help='The name of the  input file\'s column containing the SOM cell attribution (default=SOM_CELL)')
    parser.add_argument('--input_pdz_col', type=str, 
                         help='The name of the  input file\'s column containing the PDZ')
    parser.add_argument('--input_weight_col', type=str, 
                         help='The name of the  input file\'s column containing the weight')
    parser.add_argument('--weight_method_name', type=str, default="DEFAULT",
                         help='The name of the method used to compute the weight')
    
    
    parser.add_argument('--output_file', type=str, 
                         help='The output file containg the stacked PDZ for the SOM cells')
    parser.add_argument('--output_cell_id_col', type=str, default="BIAS_ID", 
                         help='The name of the  output file\'s column containing the SOM cell attribution (default=BIAS_ID)')
    parser.add_argument('--output_pdz_col', type=str, default = "CO_ADDED_PDZ", 
                         help='The name of the  output file\'s column containing the stacked PDZ (default=CO_ADDED_PDZ)')
    
    return parser
    
def checkColumn(table, column):
    return column in table.colnames
      
        
def getIndexFromCellId(cell_id, som_dim_2):
    first = cell_id // 10000
    second = cell_id % 10000
    return int(first*som_dim_2 + second)

def getCellIdFromIndex(index, som_dim_2):
    first = index // som_dim_2
    second = index % som_dim_2
    return  int(first*10000 + second)
    
def add_pdz(pdz_1, weight_1, pdz_2, weight_2):
    return np.array(pdz_1)*weight_1 + np.array(pdz_2)*weight_2
    
def _inputFilePath(args):
    args_name = args.input_catalog_file
    file_name = 'Input.fits'
    if args_name!= None and  len(args_name)!=0:
        file_name = args_name
    
    if not file_name.startswith("/"):
        file_name = os.path.join( args.workdir, file_name)
        
    return file_name
    
def _outputFilePath(args):
    args_name = args.output_file
    file_name = 'Output.fits'
    if args_name!= None and  len(args_name)!=0:
        file_name = args_name
    
    if not file_name.startswith("/"):
        file_name = os.path.join( args.workdir, file_name)
        
    return file_name


def stackPdz(som_dim_1, som_dim_2, pdz_size, input_cat, cell_id_column, weight_column, pdf_column):
    res = np.zeros([som_dim_1*som_dim_2,pdz_size])
    for i in range(len(input_cat)):
        cellId = input_cat[cell_id_column][i]
        weight = input_cat[weight_column][i]
        if (not math.isfinite(weight)) or weight<0:
            weight = 0
        pdz = input_cat[pdf_column][i]
        if (math.isfinite(np.sum(pdz))):
            index = getIndexFromCellId(cellId, som_dim_2)
            res[index] = add_pdz(res[index], 1.0, pdz, weight)
    return res
    
def createOutputTable(som_dim_1, som_dim_2, res, out_cell_id_column, out_pdf_column):
    cell_id = np.zeros([som_dim_1*som_dim_2])
    pdzs = []
    for index in range(som_dim_1*som_dim_2):
        cell_id[index] = getCellIdFromIndex(index, som_dim_2)
        pdzs.append(res[index,:])
    t = Table()
    t[out_cell_id_column] = cell_id
    t[out_cell_id_column] = t[out_cell_id_column].astype(np.dtype('int32'))
    t[out_pdf_column] = pdzs
    return t
    
def mainMethod(args):# Read and check input
    som_dim_1 = args.som_size_x
    som_dim_2 = args.som_size_y
    pdz_size = args.pdz_size
    input_cat = _inputFilePath(args)
    cell_id_column= args.input_cell_id_col
    pdf_column = args.input_pdz_col
    weight_column = args.input_weight_col
    output_cat = _outputFilePath(args)
    out_cell_id_column= args.output_cell_id_col
    out_pdf_column = args.output_pdz_col
    
    logger.info('# Reading the catalog : {}'.format(input_cat))
    input_cat = Table.read(input_cat)
    if not checkColumn(input_cat, cell_id_column):  
        logger.info('The column <{}> do not belongs to the catalog'.format(cell_id_column))
        sys.exit(1)
    if not checkColumn(input_cat, pdf_column):  
        logger.info('The column <{}> do not belongs to the catalog'.format(pdf_column))
        sys.exit(1)
    if not checkColumn(input_cat, weight_column):  
        logger.info('The column <{}> do not belongs to the catalog'.format(weight_column))
        sys.exit(1)
    
   
    logger.info('# Stack PDZ')
    res = stackPdz(som_dim_1, som_dim_2, pdz_size, input_cat, cell_id_column, weight_column, pdf_column)
    
    logger.info('# Writing the catalog : {}'.format(output_cat))
    t = createOutputTable(som_dim_1, som_dim_2, res, out_cell_id_column, out_pdf_column)
    
    hdul = fits.hdulist
    t.meta['WLMETHOD'] = args.weight_method_name
    
    hdu = fits.PrimaryHDU()
    hdul = fits.HDUList([hdu, fits.BinTableHDU(t)])
    hdul[1].name="CO_ADDED"
    
    if os.path.exists(output_cat):
        os.remove(output_cat)
    hdus_ref.writeto(output_cat)

