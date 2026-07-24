#ifndef __ERROR_H__
#define __ERROR_H__

///////////////////////////////////////////////////////////////////////////////
//ÍšÓÃŽíÎó
#define LYF_ERR_GNL_SUCCESS				0x20000000			// ³É¹Š
#define	LYF_ERR_GNL_UNKNOW				0x20000001			// ÎŽÖªŽíÎó
#define LYF_ERR_GNL_PARAM				0x20000002			// ²ÎÊý²»ÕýÈ·
#define LYF_ERR_GNL_PSD					0x20000004			// ÃÜÂëŽíÎó
#define LYF_ERR_GNL_CET_THREAD			0x20000005			// ŽŽœšÏß³ÌÊ§°Ü
#define LYF_ERR_GNL_INV_HANDLE			0x20000006			// ÎÞÐ§µÄŸä±ú
#define LYF_ERR_GNL__TIME				0x20000007			// Ê±Œä×ª»»³öŽí
#define LYF_ERR_GNL_NOINIT				0x20000008			// ÎŽ³õÊŒ»¯
#define LYF_ERR_GNL_HASHCOUNT				0x20000009

///////////////////////////////////////////////////////////////////////////////
//ŒÓÃÜËøŽíÎó
#define LYF_ERR_DOG_PSD_USR_PSD			0x20000103			// ÓÃ»§ÃÜÂë»ò¹ÜÀíÃÜÂëŽíÎó
#define LYF_ERR_DOG_USR_PSD				0x20000104			// ÓÃ»§ÃÜÂëŽíÎó
#define LYF_ERR_DOG_LMT					0x20000105			// ÆÚÏÞÃÜÂëŽíÎó
#define LYF_ERR_DOG_NODOG				0x20000106			// ÕÒ²»µœŒÓÃÜ¹· 
#define LYF_ERR_DOG_PSD					0x20000107			// ¹ÜÀíÃÜÂëŽíÎó
#define LYF_ERR_DOG_AXPSD				0x20000108			// ¶¯Ì¬ÃÜÂëŽíÎó
#define LYF_ERR_DOG_HW					0x20000109			// µ×²ãÓ²Œþ²Ù×÷Ê§°Ü
#define LYF_ERR_DOG_ADDR				0x2000010A			// µØÖ·Ð£ÑéŽíÎó

///////////////////////////////////////////////////////////////////////////////
//Ê±ÖÓËøŽíÎó
#define LYF_ERR_8K_RESETTIME_ONCE_IN_ONE_DAY		0x20000201			// Ã¿ÌìÖ»ÄÜÖØÉèÒ»ŽÎÊ±Œä
#define LYF_ERR_8K_RESETTIME_3MIN_ONE_DAY		0x20000202			// Ã¿ÌìÔÊÐí×îŽóÊ±ŒäÎó²îÎª3·ÖÖÓ
#define LYF_ERR_8K_HW_SETTIME				0x20000203			// ÉèÖÃÊ±Œä³öŽí
#define LYF_ERR_8K_HW_READTIME				0x20000204			// ¶ÁÈ¡Ê±Œä³öŽí
#define LYF_ERR_8K_HW_UNKNOW_LMT_TYPE			0x20000205			// ÎŽÖªµÄŒÆÊ±ŒÆŽÎÀàÐÍ

///////////////////////////////////////////////////////////////////////////////
#define LYF_BUFFER_TOO_SMALL				0x20000301			//GetSn中用到				
#endif	//endif __ERROR_H__

