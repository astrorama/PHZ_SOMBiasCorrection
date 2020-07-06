import sys
import argparse
import ElementsKernel.Logging as log
from shutil import copyfile
import os
from astropy.io import fits
from astropy.table import Table
from astropy.table import Column
import numpy as np

logger = log.getLogger('MergeSomPdzWlMethodAdder')

### Define the program option

def defineSpecificProgramOptions():
    parser = argparse.ArgumentParser() 
                        
    
    parser.add_argument('--input_fits_file', type=str, 
                         help='The .fits file containing the data')   

    parser.add_argument('--weight_method_name', type=str, default="DEFAULT",
                         help='The name of the method used to compute the weight')
    
    parser.add_argument('--output_file', type=str, 
                         help='The output .fits file with the WLMETHOD added')
    
    return parser
    

    
def mainMethod(args):# Read and check input
    
    input_cat = _inputFilePath(args)
  
    output_cat = _outputFilePath(args)
    
    logger.info('# Reading the catalog : {}'.format(input_cat))
    input_cat = Table.read(input_cat)
    
    input_cat.write(output_cat, format='fits') 
    
    # Add the header keyword
    hdulist = fits.open(output_cat)
    hdulist[1].header['WLMETHOD'] = args.weight_method_name
    hdulist.writeto(output_cat, overwrite=True)
    
    
