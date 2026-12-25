/**
* @author      Jeremy Simon Thornton
* @copyright   2024, 2025,2026 Jeremy Simon Thornton
*
*/
#include "dos_file_services.h"
#include "dos_error_types.h"
#include "dos_error_codes.h"
#include "dos_services_constants.h"
#include "dos_file_types.h"

/**
 * @brief INT 21,1A - Set Disk Transfer Address
 *
 * AH = 1A
 * DS:DX = pointer to disk transfer area
 * returns nothing
 */
#pragma disable_message(107)    // the result is left in AX/AL by the __asm block
dos_error_code_t dos_set_dta(dos_dta_t* dta) {
    __asm {
        .8086
        push    ds

        lds     dx, dta                             ; DS:DX = pointer to DTA
        mov     ah, DOS_SET_DISK_TRANSFER_ADDRESS   ; 1Ah
        int     DOS_SERVICE
        mov     ax, DOS_SUCCESS

        pop     ds
    }
}
#pragma enable_message(107)

/**
 * @brief INT 21,2F - Get Disk Transfer Address
 *
 * AH = 2F
 * on return:
 * ES:BX = pointer to current DTA
 */
#pragma disable_message(107)    // the result is left in AX/AL by the __asm block
dos_error_code_t dos_get_dta(dos_dta_t** dta) {
    __asm {
        .8086
        push    di
        push    es
        push    ds

        mov     ah, DOS_GET_DISK_TRANSFER_ADDRESS   ; 2Fh
        int     DOS_SERVICE
        lds     di, dta             ; DS:DI = pointer to pointer
        mov     [di], bx            ; offset
        mov     [di + 2], es        ; segment
        mov     ax, DOS_SUCCESS

        pop     ds
        pop     es
        pop     di
    }
}
#pragma enable_message(107)

/**
* INT 21,36 - Get Disk Free Space
* AH = 36h
* DL = drive number (0=default, 1=A:)
*
* on return:
* AX = sectors per cluster
*    = FFFF if drive is invalid
* BX = number of available clusters
* CX = number of bytes per sector
* DX = number of clusters per drive
*
* - used to determine available space on specified disk
* - see INT 21,1B   INT 21,1C
*/
#pragma disable_message(107)    // the result is left in AX/AL by the __asm block
dos_error_code_t dos_get_disk_free_space(unsigned char drive_number, dos_file_disk_space_info_t* info) {
    __asm {
        .8086
        push    di
        push    ds

        mov     dl, drive_number
        mov     ah, DOS_GET_DISK_FREE_SPACE
        int     DOS_SERVICE
        cmp     ax, DOS_ERROR                      ; FFFFh = invalid drive
        jne     OK
        mov     ax, DOS_INVALID_DRIVE_SPECIFIED
        jmp     END
OK:     lds     di, info
        mov     [di], ax                    ; sectors per cluster
        mov     [di + 2], bx                ; available clusters
        mov     [di + 4], cx                ; bytes per sector
        mov     [di + 6], dx                ; clusters per drive
        mov     ax, DOS_SUCCESS             ; return value

END:    pop     ds
        pop     di
    }
}
#pragma enable_message(107)

/**
* INT 21, 3C - Create File Using Handle
* AH = 3C
* CX = file attribute(see FILE ATTRIBUTES)
* DS:DX = pointer to ASCIIZ path name
*
* on return :
* CF = 0 if successful
*    = 1 if error
* AX = files handle if successful
*    = error code if failure(see DOS ERROR CODES)
*
* @note - if file already exists, it is truncated to zero bytes on opening
*/
#pragma disable_message(107)    // the result is left in AX/AL by the __asm block
dos_error_code_t dos_create_file(const char* path_name, dos_file_attributes_t create_attributes, dos_file_handle_t* fhandle) {
    __asm {
        .8086
        push    di
        push    ds

        lds     dx, path_name
        mov     cx, create_attributes
        mov     ah, DOS_CREATE_FILE_USING_HANDLE
        int     DOS_SERVICE
        jc      END                             ; AX = error code return value
        lds     di, fhandle
        mov     [di], ax                        ; AX = file handle
        mov     ax, DOS_SUCCESS                 ; AX = return value

END:    pop     ds
        pop     di
    }
}
#pragma enable_message(107)

/**
* INT 21,3D Open File Using Handle
* AH = 3D
* AL = open access mode
*      00  read only
*      01  write only
*      02  read/write
* DS:DX = pointer to an ASCIIZ file name
*
* on return:
* AX = file handle if CF not set
*    = error code if CF set  (see DOS ERROR CODES)
*/
#pragma disable_message(107)    // the result is left in AX/AL by the __asm block
dos_error_code_t dos_open_file(const char* path_name, unsigned char access_attributes, dos_file_handle_t* fhandle) {
    __asm {
        .8086
        push    di
        push    ds

        lds     dx, path_name
        mov     al, access_attributes
        mov     ah, DOS_OPEN_FILE_USING_HANDLE
        int     DOS_SERVICE
        jc      END                             ; AX = error code return value
        lds     di, fhandle
        mov     [di], ax                        ; AX = file handle
        mov     ax, DOS_SUCCESS                 ; AX = return value

END:    pop     ds
        pop     di
    }
}
#pragma enable_message(107)

/**
* INT 21,3E - Close File Using Handle
* AH = 3E
* BX = file handle to close
*
* on return:
* AX = error code if CF set  (see DOS ERROR CODES)
*
* - if file is opened for update, file time and date stamp as well as file size are updated in the directory
* - handle is freed
*/
#pragma disable_message(107)    // the result is left in AX/AL by the __asm block
dos_error_code_t dos_close_file(dos_file_handle_t fhandle) {
    __asm {
        .8086
        mov     bx, fhandle
        mov     ah, DOS_CLOSE_FILE_USING_HANDLE
        int     DOS_SERVICE
        jc      END                             ; AX = error code return value
        mov     ax, DOS_SUCCESS                 ; AX = return value
END:
    }
}
#pragma enable_message(107)

/**
* INT 21,3F - Read From File or Device Using Handle
* AH = 3F
* BX = file handle
* CX = number of bytes to read
* DS:DX = pointer to read buffer
*
* on return:
* AX = number of bytes read is CF not set
*    = error code if CF set  (see DOS ERROR CODES)
*
* - read specified number of bytes from file into buffer DS:DX
* - when AX is not equal to CX then a partial read occurred due to end of file
* - if AX is zero, no data was read, and EOF occurred before read
*/
#pragma disable_message(107)    // the result is left in AX/AL by the __asm block
dos_error_code_t dos_read_file(dos_file_handle_t fhandle, unsigned short do_bytes, char* buffer, unsigned short* done_bytes) {
    __asm {
        .8086
        push    di
        push    ds

        lds     dx, buffer
        mov     cx, do_bytes
        mov     bx, fhandle
        mov     ah, DOS_READ_FILE_OR_DEVICE_USING_HANDLE
        int     DOS_SERVICE
        jc      END
        lds     di, done_bytes
        mov     [di], ax                        ; AX = number of bytes read is CF not set
        mov     ax, DOS_SUCCESS                 ; AX = return code

END:    pop     ds
        pop     di
    }
}
#pragma enable_message(107)

/**
* INT 21,40 - Write To File or Device Using Handle
* AH = 40h
* BX = file handle
* CX = number of bytes to write, a zero value truncates/extends the file to the current file position
* DS:DX = pointer to write buffer
*
* on return:
* AX = number of bytes written if CF not set
*    = error code if CF set  (see DOS ERROR CODES)
*
* - if AX is not equal to CX on return, a partial write occurred
* - this function can be used to truncate a file to the current file position by writing zero bytes
*/
#pragma disable_message(107)    // the result is left in AX/AL by the __asm block
dos_error_code_t dos_write_file(dos_file_handle_t fhandle, unsigned short do_bytes, const char* buffer, unsigned short* done_bytes) {
    __asm {
        .8086
        push    di
        push    ds

        lds     dx, buffer
        mov     cx, do_bytes
        mov     bx, fhandle
        mov     ah, DOS_WRITE_FILE_OR_DEVICE_USING_HANDLE
        int     DOS_SERVICE
        jc      END
        lds     di, done_bytes
        mov     [di], ax                        ; AX = number of bytes written is CF not set
        mov     ax, DOS_SUCCESS                 ; AX = return code

END:    pop     ds
        pop     di
    }
}
#pragma enable_message(107)

/**
* INT 21,41 - Delete File
* AH = 41h
* DS:DX = pointer to an ASCIIZ filename
*
* on return:
* AX = error code if CF set  (see DOS ERROR CODES)
*
* - marks first byte of file directory entry with E5 to indicate the file has been deleted.
* - The rest of the directory entry stays intact until reused.
* - FAT pointers are returned to DOS
* @note - documented as not accepting wildcards in filename but actually does in several DOS versions
*/
#pragma disable_message(107)    // the result is left in AX/AL by the __asm block
dos_error_code_t dos_delete_file(const char* path_name) {
    __asm {
        .8086
        push    ds

        lds     dx, path_name
        mov     ah, DOS_DELETE_FILE
        int     DOS_SERVICE
        jc      END                         ; AX = error code if CF set
        mov     ax, DOS_SUCCESS             ; ensure AX correct

END:    pop     ds
    }
}
#pragma enable_message(107)

/**
* INT 21,42 - Move File Pointer Using Handle
* AH = 42h
* AL = origin of move:
*      00 = beginning of file plus offset  (SEEK_SET)
*      01 = current location plus offset    (SEEK_CUR)
*      02 = end of file plus offset  (SEEK_END)
* BX = file handle
* CX:DX = (signed) offset from origin of new file position
*
* on return:
* CF clear if successful
*     DX:AX = new file position in bytes from start of file
*     DX = high order word of number of bytes to move
*     AX = low order word of number of bytes to move
* CF set on error
*    AX = error code
*
* @note WARNING: for origins 01h and 02h, the pointer may be positioned before the
* start of the file; no error is returned in that case (except under Windows NT),
* but subsequent attempts at I/O will produce errors.
* If the new position is beyond the current end of file, the file will be extended by the next write!
* For FAT32 drives, the file must have been opened with AX=6C00h with the "extended size"
* flag in order to expand the file beyond 2GB
*
* @note BUG: using this method to grow a file from zero bytes to a very large size
* can corrupt the FAT in some versions of DOS; the file should first
* be grown from zero to one byte and then to the desired large size
*/
#pragma disable_message(107)    // the result is left in AX/AL by the __asm block
dos_error_code_t dos_move_file_pointer(dos_file_handle_t fhandle, dos_file_position_t foffset, unsigned char forigin, dos_file_position_t* new_pos) {
    __asm {
        .8086
        push    di
        push    ds

        mov     dx, WORD PTR [foffset]      ; DX low order word of fposition
        mov     cx, WORD PTR [foffset + 2]  ; CX hi order word of fposition
        mov     bx, fhandle
        mov     al, forigin                 ; SEEK_SET, SEEK_CUR, SEEK_END
        mov     ah, DOS_MOVE_FILE_POINTER_USING_HANDLE
        int     DOS_SERVICE
        jc      END                         ; AX = return error code
        lds     di, new_pos
        mov     [di], ax                    ; DX:AX = new file position (32-bit)
        mov     [di + 2], dx
        mov     ax, DOS_SUCCESS             ; AX return value

END:    pop     ds
        pop     di
    }
}
#pragma enable_message(107)

/**
* INT 21,43 - Get/Set File Attributes
* AH = 43h
* AL = 00 to get attribute
*    = 01 to set attribute
* DS:DX = pointer to an ASCIIZ path name
* CX = attribute to set
*
* |5|4|3|2|1|0|  CX  valid file attributes
*  | | | | | `---- 1 = read only
*  | | | | `----- 1 = hidden
*  | | | `------ 1 = system
*  | `--------- not used for this call
*  `---------- 1 = archive
*
* on return:
* AX = error code if CF set  (see DOS ERROR CODES)
* CX = the attribute if AL was 00
*/
#pragma disable_message(107)    // the result is left in AX/AL by the __asm block
dos_error_code_t dos_get_file_attributes(const char* path_name, dos_file_attributes_t* attr) {
    __asm {
        .8086
        push    di
        push    ds

        lds     dx, path_name
        xor     al, al                  ; AL = 00 to get attribute
        mov     ah, DOS_FILE_ATTRIBUTES
        int     DOS_SERVICE
        jc      END
        lds     di, attr
        mov     [di], cx
        mov     ax, DOS_SUCCESS

END:    pop     ds
        pop     di
    }
}
#pragma enable_message(107)

/**
* @note DOSBOX does not allow
* @see file::attributes_t get_file_attributes(char* path_name)
*/
#pragma disable_message(107)    // the result is left in AX/AL by the __asm block
dos_error_code_t dos_set_file_attributes(const char* path_name, dos_file_attributes_t attributes) {
    __asm {
        .8086
        push    ds

        lds     dx, path_name
        mov     cx, attributes
        mov     al, 1                   ; AL = 01 to set attribute
        mov     ah, DOS_FILE_ATTRIBUTES
        int     DOS_SERVICE
        jc      END
        mov     ax, DOS_SUCCESS

END:    pop     ds
    }
}
#pragma enable_message(107)

/**
* INT 21,4E - Find First Matching File
* AH = 4E
* CX = file attribute to search for
* DS:DX = pointer to ASCIIZ filespec (wildcards allowed)
*
* on return:
* CF clear if file found, DTA filled with file info
* CF set on error:
* AX = 02 file not found
*    = 18 no more files
*
* - returns information on first file matching specifications
* - use INT 21,4F to retrieve following file matches
* - DOS 2.x cannot find . and .. entries, while DOS 3.x can, unless they represent the root directory
* - character devices return a zero for size, time and date in DOS 2.x,
*   while DOS 3.0 returns a 40h attribute and current time and date.
* - multiple calls to this function with a character device will result in unpredictable results
* - normal files are always included along with files that match the
*   requested attributes except when the LABEL attribute is requested.
*   DOS 2.x returns all normal files when label is specified but 3.x doesn't.
*   It's up to the programmer to determine which actually match the requested attributes!
* - bit 8 of CX (file attributes) indicates Novell Netware shareable
*
* @note caller is responsible for ensuring DTA is set before calling
*/
#pragma disable_message(107)    // the result is left in AX/AL by the __asm block
dos_error_code_t dos_find_first_file(const char* filespec, dos_file_attributes_t attributes) {
    __asm {
        .8086
        push    ds

        lds     dx, filespec
        mov     cx, attributes
        mov     ah, DOS_FIND_FIRST_MATCHING_FILE
        int     DOS_SERVICE
        jc      END
        mov     ax, DOS_SUCCESS

END:    pop     ds
    }
}
#pragma enable_message(107)

/**
* INT 21,4F - Find Next Matching File
* AH = 4F
* DTA must be set and populated from a prior dos_find_first_file call
*
* on return:
* CF clear if file found, DTA updated with file info
* CF set on error:
* AX = 18 no more files
*
* @note caller is responsible for ensuring DTA is set before calling
*/
#pragma disable_message(107)    // the result is left in AX/AL by the __asm block
dos_error_code_t dos_find_next_file() {
    __asm {
        .8086
        mov     ah, DOS_FIND_NEXT_MATCHING_FILE
        int     DOS_SERVICE
        jc      END
        mov     ax, DOS_SUCCESS
END:
    }
}
#pragma enable_message(107)

/**
 * INT 21,56 - Rename File
 *  AH = 56h
 *  DS:DX = pointer to old ASCIIZ path/filename
 *  ES:DI = pointer to new ASCIIZ path/filename
 * on return:
 *  AX = error code if CF set
 */
#pragma disable_message(107)    // the result is left in AX/AL by the __asm block
dos_error_code_t dos_rename_file(const char* old_path, const char* new_path) {
    __asm {
        .8086
        push    ds
        push    es

        lds     dx, old_path
        les     di, new_path
        mov     ah, DOS_RENAME_FILE
        int     DOS_SERVICE
        jc      END
        mov     ax, DOS_SUCCESS

END:    pop     es
        pop     ds
    }
}
#pragma enable_message(107)
