#define _GLOB_DEF

#define FPO_OUT_TSTAMP_UVP

/* To ignore max(), min() on MSVC */
#ifdef _MSC_VER
#define NOMINMAX
#endif
#if defined WIN32 && defined _MT_ENABLED
#include <process.h>
#endif

#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

#ifndef _MultiCore

#ifndef _BUF_CTRL
#define BUF_CTRL_t unsigned
#define init_buf_ctrl_ipio(ip, nport, sock_type, server_mode, num_clients, to0from1, nbuf, buflen, event_delay, flog) (BUF_CTRL_t *) (~0)
#define fini_buf_ctrl_ipio(b, s)
#endif

#endif

#include "fpo/structs.h"
#include "fpo/SD.h"
#include "fpo/par_mod.h"

#include "tpo/ils_def.h"

#include "uvp/uvp_glob.h"
#include "uvp/uvp_ctrl.h"
#include "functions_dll.h"

//************************************************************************************************************
//************************************************************************************************************
//************************************************************************************************************
//************************************************************************************************************
//************************************************************************************************************
//************************************************************************************************************

int min_decimals = 4;


void M32DataToMsg(const BUF_TR_vars_t& vars, std::vector<BUF_TR_attr_t>& attr, 
							std::vector<m32_t>& par_32, MessagesData* msgs_data)
{
	//service
	msgs_data->service.init_flag = vars.init_flag;
	msgs_data->service.max1 = vars.max1;
	msgs_data->service.max2 = vars.max2;
	msgs_data->service.count_nk_cel = vars.count_nk_cel;
	msgs_data->service.buf_nk_cel = vars.buf_nk_cel;
	msgs_data->service.count_cel = vars.count_cel;
	msgs_data->service.buf_cel = vars.buf_cel;
	msgs_data->service.start_attr = vars.start_attr;
	msgs_data->service.last_attr = vars.last_attr;
	msgs_data->service.start_ind = vars.start_ind;
	msgs_data->service.last_ind = vars.last_ind;

	//msgs_data->data.resize(msgs_data->service.count_nk_cel);
	
	typedef MessagesData MD;
	for(int i = 0; i < msgs_data->service.count_nk_cel; ++i)
	{
		std::map<int, MsgParam> map;
		map[MD::NCEL] = MsgParam(attr[i].Ncel);
		map[MD::N_K] = MsgParam(attr[i].n_k);
		
		map[MD::NOM_B] = MsgParam(par_32[i].nom_b);
		map[MD::NOM_M] = MsgParam(par_32[i].nom_M);
		map[MD::P_SOOB] = MsgParam(par_32[i].p_soob);
		map[MD::P_TR] = MsgParam(par_32[i].p_tr);

		map[MD::SHST] = MsgParam(par_32[i].shst);
		map[MD::DLST] = MsgParam(par_32[i].dlst);
		map[MD::EE] = MsgParam(par_32[i].ee);
		map[MD::AE] = MsgParam(par_32[i].ae);
		map[MD::BE] = MsgParam(par_32[i].be);

		map[MD::T_OBN] = MsgParam(par_32[i].t_obn);
		map[MD::T_SOPR] = MsgParam(par_32[i].t_sopr);
		map[MD::T1] = MsgParam(par_32[i].t[0]);
		map[MD::T2] = MsgParam(par_32[i].t[1]);
		map[MD::T3] = MsgParam(par_32[i].t[2]);
		map[MD::T4] = MsgParam(par_32[i].t[3]);
		map[MD::AZST] = MsgParam(par_32[i].azst);
		map[MD::DAZST] = MsgParam(par_32[i].dazst);

		map[MD::P_CAM] = MsgParam(par_32[i].p_cam);
		map[MD::P_CAM1] = MsgParam(par_32[i].p_cam1);
		map[MD::P_IDENT0] = MsgParam(par_32[i].p_ident0);
		map[MD::P_BLAG] = MsgParam(par_32[i].p_blag);
		map[MD::N_N] = MsgParam(par_32[i].n_n);
		map[MD::N_V] = MsgParam(par_32[i].n_v);
		map[MD::PD] = MsgParam(par_32[i].Pd);
		map[MD::N_ST] = MsgParam(par_32[i].n_st);

		map[MD::X0] = MsgParam(par_32[i].x0);
		map[MD::Y0] = MsgParam(par_32[i].y0);

		map[MD::TMIN] = MsgParam(par_32[i].tmin);
		map[MD::TMAX] = MsgParam(par_32[i].tmax);

		map[MD::A01] = MsgParam(par_32[i].a01);
		map[MD::A11] = MsgParam(par_32[i].a11);
		map[MD::A21] = MsgParam(par_32[i].a21);
		map[MD::B01] = MsgParam(par_32[i].b01);
		map[MD::B11] = MsgParam(par_32[i].b11);
		map[MD::B21] = MsgParam(par_32[i].b21);

		map[MD::A02] = MsgParam(par_32[i].a02);
		map[MD::A12] = MsgParam(par_32[i].a12);
		map[MD::A22] = MsgParam(par_32[i].a22);
		map[MD::B02] = MsgParam(par_32[i].b02);
		map[MD::B12] = MsgParam(par_32[i].b12);
		map[MD::B22] = MsgParam(par_32[i].b22);

		map[MD::TIP] = MsgParam(par_32[i].tip);
		map[MD::KL] = MsgParam(par_32[i].kl);
		map[MD::GOS] = MsgParam(par_32[i].gos);

		map[MD::P_VOSST] = MsgParam(par_32[i].p_vosst);
		map[MD::P_SB] = MsgParam(par_32[i].p_sb);
		map[MD::NSBKDR] = MsgParam(par_32[i].Nsbkdr);
		map[MD::NSBFR] = MsgParam(par_32[i].Nsbfr);
		map[MD::NSBPO] = MsgParam(par_32[i].NsbPO);
		map[MD::NB_SLI] = MsgParam(par_32[i].NB_SLI);

		map[MD::N_AM32] = MsgParam(par_32[i].n_aM32);


		#if defined _PKOOI_O1 || defined _PKOOI_O2 || defined _PKOOI_O3
			map[MD::P_AZIM] = MsgParam(par_32[i].p_azim);
			map[MD::PR] = MsgParam(par_32[i].Pr);
			map[MD::R] = MsgParam(par_32[i].R);
			map[MD::ROR] = MsgParam(par_32[i].ROR);
		#endif

		msgs_data->data.push_back(map);
	}
}



int getNumByName(char* fname)
{
	char* tmp = strrchr(fname, '_');
	int size = strstr(tmp, ".") - tmp - 1;
	char str_num[10];
	strncpy(str_num, tmp + 1, size);
	return strtoul(str_num, (char **)NULL, 10);
}

int processFrame(UVP_O1_CTRL_t *uvp_o1_ctrl, char* fname)
{
	FILE *f;
	uvp_glob_t          *globals = uvp_o1_ctrl->globals;
	piel_t              *ukils = globals->ukils;
	get_eils(sd_o1_t, SD1, ukils);

	if ((f = fopen(fname, "rb")) != NULL) 
	{
		fread((unsigned char *)uvp_o1_ctrl->buf_ik, sizeof (unsigned char), uvp_o1_ctrl->buf_ik_sz, f);
		fclose(f);
	}
	else
		return 1;

	if (!uvp_o1_ctrl->globals->stop)
		uvp_o1_ctrl->p_buf_ik = 1;
	/*
    * Обработка кадра
    */
	BeforeKadrActionsO1(uvp_o1_ctrl);

    KadrDataProcessing(uvp_o1_ctrl->globals);

    /* Подготовка выдачи результатов */
    AfterKadrActionsO1(uvp_o1_ctrl);

	
	fflush(stdout);
	return 0;
}

int initAll(UVP_CTRL_t& uvp_ctrl_loc, int nk1, char* Film_dir, int need_xls = 0)
{
	int     pnodes = 0,  pnode = 0, 
			iolog_flag = 0, role = UVP_TO,
			broadcast_kadr = 0, create_film_dirs = 0,
			m32_count = 0, i = 0;

	char    *Film_dir_u = NULL, *Dcim_dir = NULL, 
			*Dcim_dir_u = NULL,	*ip = NULL;

	 UVP_CTRL_t *uvp_ctrl = &uvp_ctrl_loc;

	 unsigned int print_scale = need_xls ? 0xFFFFFFFF : 0;

	 gupr_t  Gupr_loc, *Gupr = &Gupr_loc;

	#ifdef _FM_O1
		role = UVP_O1;
	#endif

	UVP_ctrl_init(uvp_ctrl, (unsigned char)(role == UVP_TO),
        (unsigned char)pnode, (unsigned char)role, (unsigned char)pnodes, iolog_flag,
        Film_dir, Film_dir_u, nk1, create_film_dirs, print_scale);

    UVP_Dcim_init(uvp_ctrl, Dcim_dir, Dcim_dir_u);

	kooiSIGinit();

	if (UVP_o1_ctrl_init(uvp_ctrl, ip, broadcast_kadr))
        return -1;
	else
		return 0;
}

void UVP_o1_ctrl_kadr_One(UVP_O1_CTRL_t *uvp_o1_ctrl, int n, char* format)
{
	char full_fname[256];
	sprintf(full_fname, format, n);
	processFrame(uvp_o1_ctrl, full_fname);
}

void UVP_o1_ctrl_kadr_BinVersion(
    UVP_O1_CTRL_t *uvp_o1_ctrl, int st_nk, int end_nk)
{
	char full_fname[256];
	struct _finddata_t fileinfo;
	int cur_num = -1, res = 0;
	char* tmp_ss = uvp_o1_ctrl->uvp_ctrl->s2;
	long hFile = 0;
	if(st_nk == -1)
		st_nk = 1;
	{
		char dir[256];
		(void) snprintf(dir, 256, "%s/%s", uvp_o1_ctrl->uvp_ctrl->Film_dir, "/*frame*.bin");
		hFile = _findfirst(dir, &fileinfo);
	}
	
	if (hFile == -1)
		return;
	
	cur_num = getNumByName(fileinfo.name);
	uvp_o1_ctrl->globals->nk = cur_num;
	

	while(cur_num < st_nk)
	{
		res = _findnext(hFile, &fileinfo);
		if (res)
			return;
		else
			cur_num = getNumByName(fileinfo.name);
	}
	if (res)
	{
		(void) snprintf(full_fname, 256, "%s/%s", uvp_o1_ctrl->uvp_ctrl->Film_dir, fileinfo.name);
		if(processFrame(uvp_o1_ctrl, full_fname))
			printf("Error not found file %s", full_fname);
	}
	while(1)
	{
		res = _findnext(hFile, &fileinfo);
		if (res)
			break;

		cur_num = getNumByName(fileinfo.name);
		uvp_o1_ctrl->globals->nk = cur_num;
		(void) snprintf(full_fname, 256, "%s/%s", uvp_o1_ctrl->uvp_ctrl->Film_dir, fileinfo.name);
		processFrame(uvp_o1_ctrl, full_fname);
	}
	_findclose(hFile);
}

int catchSP(char* Film_dir, int st_nk, int end_nk, BUF_TR_vars_t* vars, 
			std::vector<BUF_TR_attr_t>& attr, std::vector<m32_t>& par_32,
			int need_xls)
{
	int i = 0;
	int nk1 =  (st_nk == -1) ? 1 : st_nk;
	UVP_CTRL_t uvp_ctrl_loc;
	if(initAll(uvp_ctrl_loc, nk1, Film_dir, need_xls))
		return -1;

	 if(end_nk != -1)
	 {
		long hFile = 0;
		char dir[256];
		char format[256];
		struct _finddata_t fileinfo;
		char common_part[50];
		if(st_nk == -1)
			st_nk = 1;
		{
			if(end_nk < st_nk)
			{
				i = st_nk;
				st_nk = end_nk;
				end_nk = i;
			}

			(void) snprintf(dir, 256, "%s/%s", uvp_ctrl_loc.uvp_o1_ctrl->uvp_ctrl->Film_dir, 
						"*frame*.bin");

			hFile = _findfirst(dir, &fileinfo);
		}
		sscanf(fileinfo.name,"%[^0-9]", &common_part);
		for(i = st_nk; i <= end_nk; ++i)
		{
			(void) snprintf(format, 256, "%s/%s%.*d.bin", uvp_ctrl_loc.uvp_o1_ctrl->uvp_ctrl->Film_dir, 
			common_part, min_decimals, i);

			UVP_o1_ctrl_kadr_One(uvp_ctrl_loc.uvp_o1_ctrl, i, &format[0]);
		}
	 }
	 else
		UVP_o1_ctrl_kadr_BinVersion(uvp_ctrl_loc.uvp_o1_ctrl, st_nk, end_nk);

	*vars = uvp_ctrl_loc.uvp_o1_ctrl->globals->buf_m32->vars;

	attr.resize(vars->count_nk_cel);
	std::copy_n(uvp_ctrl_loc.uvp_o1_ctrl->globals->buf_m32->attr, vars->count_nk_cel, attr.begin());

	par_32.resize(vars->count_nk_cel);
	std::copy_n(uvp_ctrl_loc.uvp_o1_ctrl->globals->buf_m32->par_32, vars->count_nk_cel, par_32.begin());

	UVP_o1_ctrl_fini(&uvp_ctrl_loc.uvp_o1_ctrl);

	return 0;
};




///EXPORT FUNCTIONS
void setMinDecimalsInFname(int min_dec)
{
	min_decimals = min_dec;
}

int catchMessages(char* dir, int start_num, int end_num, MessagesData* msgs_data, int need_xls)
{
	BUF_TR_vars_t vars;
	std::vector<BUF_TR_attr_t> attr;
	std::vector<m32_t> par_32;

	int res = catchSP(dir, start_num, end_num, &vars, attr, par_32, need_xls);
	M32DataToMsg(vars, attr, par_32, msgs_data);

	return res;
}


int catchMessagesFromOneFrame(char* fname, MessagesData* msgs_data, int need_xls)
{
	int num = getNumByName(fname);
	char* tmp = strrchr(fname, '\\');
	char dir[256];
	int n = tmp - fname;
	if(n > 2)
		strncpy(dir, fname, n);
	else
	{
		tmp = strrchr(fname, '/');
		n = tmp - fname;
		strncpy(dir, fname, tmp - fname + 1);
	}
	dir[n] = '\0';
	UVP_CTRL_t uvp_ctrl_loc;
	if(initAll(uvp_ctrl_loc, 1, dir, need_xls))
		return -1;

	int res = processFrame(uvp_ctrl_loc.uvp_o1_ctrl, fname);

	std::vector<BUF_TR_attr_t> attr;
	std::vector<m32_t> par_32;

	BUF_TR_vars_t vars = uvp_ctrl_loc.uvp_o1_ctrl->globals->buf_m32->vars;

	attr.resize(vars.count_nk_cel);
	std::copy_n(uvp_ctrl_loc.uvp_o1_ctrl->globals->buf_m32->attr, vars.count_nk_cel, attr.begin());

	par_32.resize(vars.count_nk_cel);
	std::copy_n(uvp_ctrl_loc.uvp_o1_ctrl->globals->buf_m32->par_32, vars.count_nk_cel, par_32.begin());

	UVP_o1_ctrl_fini(&uvp_ctrl_loc.uvp_o1_ctrl);

	M32DataToMsg(vars, attr, par_32, msgs_data);

	return 0;
}

//************************************************************************************************************
//************************************************************************************************************
//************************************************************************************************************
//************************************************************************************************************
//************************************************************************************************************
//************************************************************************************************************


