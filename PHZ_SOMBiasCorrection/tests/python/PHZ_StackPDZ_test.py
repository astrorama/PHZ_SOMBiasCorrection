#
# Copyright (C) 2012-2020 Euclid Science Ground Segment
#
# This library is free software; you can redistribute it and/or modify it under
# the terms of the GNU Lesser General Public License as published by the Free
# Software Foundation; either version 3.0 of the License, or (at your option)
# any later version.
#
# This library is distributed in the hope that it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
# FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
# details.
#
# You should have received a copy of the GNU Lesser General Public License
# along with this library; if not, write to the Free Software Foundation, Inc.,
# 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA
#

"""
File: tests/python/PHZ_StackPDZ_test.py

Created on: 01/07/2019
Author: fdubath
"""

import sys
import py.test
import math
from astropy.io import fits
from astropy.table import Table


import PHZ_SOMBiasCorrection.StackPDZ as StackPDZ

import numpy as np



    
    

class TestStackPDZ(object):
    """
    @class TestStackPDZ
    @brief Unit Test class
    """
    def test_checkcolumn(self):
        t = Table()
        t["Col_1"] = [1,2,3]
        t["Col_2"] = [1,2,3]
        assert StackPDZ.checkColumn(t, "Col_1")
        assert not StackPDZ.checkColumn(t, "Col_3")
        
    def test_getIndexFromCellId(self):
        som_dim_y = 7
        cell_id = 0
        assert StackPDZ.getIndexFromCellId(cell_id,som_dim_y) == 0
        cell_id = 1
        assert StackPDZ.getIndexFromCellId(cell_id,som_dim_y) == 1
        cell_id = 10000
        assert StackPDZ.getIndexFromCellId(cell_id, som_dim_y) == 7
        cell_id = 20003
        assert StackPDZ.getIndexFromCellId(cell_id, som_dim_y) == 17

    def test_getCellIdFromIndex(self):
        som_dim_y = 7
        index = 0 
        assert StackPDZ.getCellIdFromIndex(index,som_dim_y) == 0
        index = 1 
        assert StackPDZ.getCellIdFromIndex(index,som_dim_y) == 1
        index = 7 
        assert StackPDZ.getCellIdFromIndex(index,som_dim_y) == 10000
        index = 17 
        assert StackPDZ.getCellIdFromIndex(index,som_dim_y) == 20003
        
    
    def test_add_pdz(self):
        pdz_1 = [0,1,2,3,4,5,6,7,8,9]
        pdz_2 = [20,19,18,17,16,15,14,13,12,11]
        weight_1 = 1
        weight_2 = 1
        
        pdz_res = StackPDZ.add_pdz(pdz_1, weight_1, pdz_2, weight_2)
        expected = [20,20,20,20,20,20,20,20,20,20]
        for i in range(len(pdz_res)):
            assert pdz_res[i]==expected[i]
            
        weight_2 = 2
        pdz_res = StackPDZ.add_pdz(pdz_1, weight_1, pdz_2, weight_2)
        expected = [40,39,38,37,36,35,34,33,32,31]
        for i in range(len(pdz_res)):
            assert pdz_res[i]==expected[i]

        weight_2 = 0
        pdz_res = StackPDZ.add_pdz(pdz_1, weight_1, pdz_2, weight_2)
        expected = pdz_1
        for i in range(len(pdz_res)):
            assert pdz_res[i]==expected[i]
        
        weight_1 = 2
        pdz_res = StackPDZ.add_pdz(pdz_1, weight_1, pdz_2, weight_2)
        expected = [0,2,4,6,8,10,12,14,16,18]
        for i in range(len(pdz_res)):
            assert pdz_res[i]==expected[i]

    def test_stackPdz(self):
        number_sources = 36
        object_id = range(number_sources)
        first = np.array([n%5 for n in range(number_sources)])
        second = np.array([n%7 for n in range(number_sources)])
        cell_attribution = first * 10000 + second
        weight = np.ones([number_sources])
        pdfs = np.zeros([number_sources,20])
        for i in range(number_sources):
            pdfs[i][0] = 1
        
        t_test = Table()
        t_test["OBJECT_ID"] = object_id
        t_test["CellId"] = cell_attribution
        t_test["pdz"] = pdfs
        t_test["weight"] = weight
        
        res = StackPDZ.stackPdz(5, 7, 20, t_test, "CellId", "weight", "pdz")
        
        assert np.sum(res[:,1:]) == 0
        assert np.sum(res[:,0]) == number_sources
        assert np.sum(res[0,0]) == 2
        assert np.sum(res[1,0]) == 1
        assert np.sum(res[2,0]) == 1
        assert np.sum(res[34,0]) == 1
        
        
    def test_stackPdzNan(self):
        number_sources = 36
        object_id = range(number_sources)
        first = np.array([n%5 for n in range(number_sources)])
        second = np.array([n%7 for n in range(number_sources)])
        cell_attribution = first * 10000 + second
        weight = np.ones([number_sources])
        pdfs = np.zeros([number_sources,20])
        for i in range(number_sources):
            pdfs[i][0] = 1
        pdfs[0][0]=float('nan')
        
        t_test = Table()
        t_test["OBJECT_ID"] = object_id
        t_test["CellId"] = cell_attribution
        t_test["pdz"] = pdfs
        t_test["weight"] = weight
        
        res = StackPDZ.stackPdz(5, 7, 20, t_test, "CellId", "weight", "pdz")
        
        assert np.sum(res[:,1:]) == 0
        assert np.sum(res[:,0]) == number_sources - 1
        assert np.sum(res[0,0]) == 1
        assert np.sum(res[1,0]) == 1
        assert np.sum(res[2,0]) == 1
        assert np.sum(res[34,0]) == 1
        
        
        
    def test_stackPdzWeight(self):
        number_sources = 5
        object_id = range(number_sources)
        cell_attribution = 0
        weight = np.array([0.,0.,0.,-1,float('nan')])
        pdfs = np.zeros([number_sources,20])
        for i in range(number_sources):
            pdfs[i][0] = 1
        
        t_test = Table()
        t_test["OBJECT_ID"] = object_id
        t_test["CellId"] = cell_attribution
        t_test["pdz"] = pdfs
        t_test["weight"] = weight
        
        res = StackPDZ.stackPdz(5, 7, 20, t_test, "CellId", "weight", "pdz")
        
        assert np.sum(res[:,1:]) == 0
        assert np.sum(res[:,0]) == 0
    
    def test_createOutputTable(self):
        res = np.zeros([35,11])
        res[0,:]=[0,1,2,3,4,5,6,7,8,9,10]
        res[7,:]=[0,2,4,6,8,10,12,14,16,18,20]
        res[34,:]=[0,3,6,9,12,15,18,21,24,27,30]
        t = StackPDZ.createOutputTable(5, 7, res, "out_cell_id_column", "out_pdf_column")
        
        assert "out_cell_id_column" in t.colnames        
        assert "out_pdf_column" in t.colnames
        assert len(t) == 35
        assert t["out_cell_id_column"][0]==0
        assert t["out_cell_id_column"][1]==1
        assert t["out_cell_id_column"][7]==10000
        assert t["out_cell_id_column"][34]==40006
        assert t["out_pdf_column"][0][1]==1
        assert t["out_pdf_column"][1][1]==0
        assert t["out_pdf_column"][2][1]==0
        assert t["out_pdf_column"][7][1]==2
        assert t["out_pdf_column"][33][1]==0
        assert t["out_pdf_column"][34][1]==3
        
        
        
        
        
        
        
        
        
