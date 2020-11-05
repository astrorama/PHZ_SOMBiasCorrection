import sys
import argparse
import ElementsKernel.Logging as log
from shutil import copyfile
import os
from astropy.io import fits
from astropy.table import Table
from astropy.table import Column
import numpy as np
import json

logger = log.getLogger('MergeSomPdzWlMethodAdder')

### Define the program option

def defineSpecificProgramOptions():
    parser = argparse.ArgumentParser() 
                        
    
    parser.add_argument('--input_fits_file', type=str, 
                         help='The .fits file containing the data')   

    parser.add_argument('--weight_method_name', type=str, default="",
                         help='The name of the method used to compute the weight')

    parser.add_argument('--file_list_with_weight_method', type=str, default="",
                         help='The file containing a json list of file which have the weight method as a header keyword')
    
    parser.add_argument('--output_file', type=str, 
                         help='The output .fits file with the WLMETHOD added')
    
    return parser
    

    
def mainMethod(args):# Read and check input
    
    input_cat = args.input_fits_file
  
    output_cat = args.output_file
    
    logger.info('# Reading the catalog : {}'.format(input_cat))
    input_cat = Table.read(input_cat)
    
    input_cat.write(output_cat, format='fits') 
    
    
    
    logger.info('# read the WLMETHODE')
    wl_methode = args.weight_method_name
    if len(wl_methode)==0:
           # Get the list of the input 
           with open(args.file_list_with_weight_method) as f:
                weight_file = json.load(f)[0]
                hdulist_weight = fits.open(weight_file)
                wl_methode = hdulist_weight[1].header['WLMETHOD']
    
    
    # Add the header keyword
    hdulist = fits.open(output_cat)
    hdulist[1].header['WLMETHOD'] = wl_methode
    hdulist.writeto(output_cat, overwrite=True)
    
    
