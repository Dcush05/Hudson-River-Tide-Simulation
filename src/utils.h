#pragma once
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include <cstdarg>
#define ASSERT(_e, ...) if (!(_e)) { \
    fprintf(stderr, "Assertion failed: (%s), file %s, line %d: ", #_e, __FILE__, __LINE__); \
    fprintf(stderr, __VA_ARGS__); \
    exit(1); \
}

#define Internal static
typedef int64_t s64;
typedef int32_t s32;
typedef int16_t s16;
typedef int8_t s8;
typedef short s2;

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t  u32;
typedef uint64_t u64;


typedef uintptr_t uptr;

typedef u64 size64;

typedef float f32;
typedef double f64;
typedef long double f128;


typedef bool b32;


typedef struct {int r,g,b,a; }Colori;

typedef struct {float r,g,b,a; }Colorf;
//vectors
typedef struct {int x, y;} Vec2i;
typedef struct {float x, y;} Vec2f;
typedef struct {int x,y,z;} Vec3i;
typedef struct {float x, y, z;} Vec3f;
typedef struct {float x, y, w, h;} Vec4f;


typedef Vec4f Color;

#if defined(_WIN32) && !defined(__EMSCRIPTEN__)
	#define WIN32_PLATFORM 1
	#define thread_local_storage __declspec(thread)
	#define WIN32_LEAN_AND_MEAN
	#include <windows.h>
	#pragma comment(lib, "user32.lib")

	static u64 page_size = 0;
	#define ALIGN_DOWN(n, a) ((n) & ~((a) - 1))
	#define ALIGN_UP(n, a) ALIGN_DOWN((n) + (a) - 1, (a))
    #define ALLOC_ALIGNMENT 16



#else
	#define NON_WIN32_ENABLED 1
	#define thread_local_storage thread_local
	#define min(a,b) (((a)<(b))?(a):(b))
#endif



#define MB(x) ((u64)x * 1000000)
typedef struct Arena
{
	u8* data;
	u8* dptr;
	u8* end;
	u64 page_size;
	u64 length;
	u64 offset;
	u64 alloc_count;

	
}Arena;




typedef struct
{
	Arena* arena;
	u64 pos;
}Temp_Arena;



#ifdef WIN32_PLATFORM
	Internal void* virtual_alloc_reserve(u64 size)
	{

		if(page_size == 0)
		{
			SYSTEM_INFO sys_info;
			GetSystemInfo(&sys_info);
			page_size = sys_info.dwPageSize;
			
		}
	
		void* data = VirtualAlloc(NULL, size, MEM_RESERVE, PAGE_NOACCESS);
		if(!data)
		{
			fprintf(stderr, "Arena memory allocation failed\n");
			return NULL;
		}
		return data;

	}

	Internal b32 virtual_commit(void* data, u64 total_size)
	{
		void* result = VirtualAlloc(data, total_size, MEM_COMMIT, PAGE_READWRITE);
		return result ? true : false;
	}
	
	Internal b32 virtual_decommit(void* data, u64 extra_size)
	{
		b32 result = VirtualFree(data,  (DWORD)extra_size, MEM_DECOMMIT);
		return result ? true : false;
	}
	Internal b32 virtual_release(void* data, u64 extra_size)
	{
		return VirtualFree(data, 0, MEM_RELEASE);
	}


	
	Internal Arena arena_alloc(u64 size)
	{
		Arena arena = {0};
		arena.data = (u8*)virtual_alloc_reserve(size);
		if(!arena.data)
			return (Arena){0};

		arena.dptr = arena.data;
		arena.end = arena.data;
		arena.length = size;
		arena.page_size = page_size;	
		return arena;
	}

	Internal void* arena_push(Arena* arena, u64 size)
	{
		if(size == 0)
			return NULL;


		size = ALIGN_UP(size, ALLOC_ALIGNMENT);


		if(size > (u64)(arena->end - arena->dptr))
		{
			if(arena->data == NULL)
			{
				*arena = arena_alloc(1024 * 1024 * 1024);
				if(arena->data == NULL)
					return NULL;
			}
			
			u64 end_offset = (u64)(arena->dptr - arena->data) + size;
			
			u64 adjusted_size = ALIGN_UP(end_offset, arena->page_size);

				
			size_t used = (size_t)(arena->dptr - arena->data);
			size_t avail = (size_t)((arena->data + arena->length) - arena->dptr);
			if ((size_t)((arena->data + arena->length) - arena->dptr) < adjusted_size) {
				fprintf(stderr, "Arena overflow D: used=%zu, requested=%zu, avail=%zu, reserved=%zu\n",
				used, adjusted_size, avail, arena->length);
				return NULL;
			}	
			
			size_t new_size = arena->end - arena->data + adjusted_size; 
			bool res = virtual_commit(arena->data, new_size /*, NOTE: not accounting for adjusted additional byte size on windows*/); 
			if(!res)
			{
				return NULL;
			}
			arena->end = arena->data + new_size;
			arena->offset = end_offset;

		}
		
		void* ptr = arena->dptr;
		arena->dptr = arena->dptr + size;
		arena->alloc_count++;
		return ptr;
		
	}
	Internal void arena_reset(Arena* arena)
	{
		if(arena)
		{
			arena->dptr = arena->data;
		}

	}




	Internal void arena_free(Arena* arena)
	{
		if(arena->data == NULL)
		{
			fprintf(stderr,"Unable to free arena ;p\n");
			return;
		
		}
		bool res = virtual_release(arena->data, arena->length);
		ASSERT(res, "Arena has not been properly freed, please check implementation\n");
		
	}


	//NOTE: //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Dylan: Scratch Arena setup code
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


	

	

#else
#define ARENA_ALIGN 16

	Internal Arena arena_alloc(u64 size)
	{
		Arena arena = {0};
		arena.data = (u8*)malloc(size);

		if(!arena.data)
		{
			fprintf(stderr, "Arena memory allocation failed\n");
			return (Arena){0};
		}
		arena.length = size;
	//	arena.dptr = arena.data;
		arena.offset = 0;
		arena.alloc_count = 0;
		return arena;
	}
	
#define ARENA_ALIGN 16

Internal void* arena_push(Arena* arena, u64 size)
{
    if (!arena || !arena->data) {
        fprintf(stderr, "Unable to allocate onto arena\n");
        return NULL;
    }

    u64 pos = (arena->offset + (ARENA_ALIGN - 1)) & ~(u64)(ARENA_ALIGN - 1);

    if (pos + size > arena->length) {
        // Don't realloc: it moves the block and invalidates every earlier pointer.
        fprintf(stderr, "Arena out of memory: need %llu, have %llu\n",
                (unsigned long long)(pos + size),
                (unsigned long long)(arena->length - pos));
        return NULL;
    }

    void* p = &arena->data[pos];
    arena->offset = pos + size;
    memset(p, 0, size);
    arena->alloc_count++;
    return p;
}
	Internal void arena_reset(Arena* arena)
	{
		if(!arena || !arena->alloc_count)
		{
			fprintf(stderr, "Unable to reset arena");
			return;
		}
		arena->offset = 0;
	}
	Internal void arena_free(Arena* arena)
	{
		if(!arena || !arena->data)
		{
			fprintf(stderr, "Unable to free arena");
			return;
		}

		free(arena->data);
		arena->data = NULL;
		arena->dptr = NULL;
		arena->length = 0;
		arena->offset = 0;


}




#endif


Internal void arena_pop(Arena* arena, u64 size)
{
	size = size < arena->offset - sizeof(Arena) ? size : arena->offset - sizeof(Arena);
	arena->offset -= size;

}


Internal void arena_pop_to(Arena* arena, u64 pos)
{
	u64 size = pos < arena->offset ? arena->offset - pos : 0;
	arena_pop(arena, size);
}


Internal void arena_clear(Arena* arena)
{
	arena_pop_to(arena, sizeof(Arena));
}



Internal Temp_Arena arena_temp_begin(Arena* arena)
{
	Temp_Arena t_arena = 
	{
		.arena = arena,
		.pos = arena->offset
	};
	return t_arena;
}


Internal void arena_temp_end(Temp_Arena temp)
{
	arena_pop_to(temp.arena, temp.pos);
}

#define MAX_SCRATCH_ARENAS 2
static thread_local_storage Arena scratch_arenas_d[MAX_SCRATCH_ARENAS] = {0, 0};
static thread_local_storage u32 in_use = 0;


Internal Temp_Arena temp_arena_scratch_get(Arena** conflicts, u32 conflicts_count, u64 size)
{
	s32 available_scratch_idx = -1;
	for(s32 i = 0; i < MAX_SCRATCH_ARENAS; ++i)
	{
		b32 found = false;
		for(u32 j = 0;  j < conflicts_count; ++j)
		{
			if(&scratch_arenas_d[i] == conflicts[j])
			{
				found = true;	
				break;

			}
		}
		if(!found)
		{
			available_scratch_idx = i;
			break;
		}
	}	
	if(available_scratch_idx == -1)
	{
		return (Temp_Arena){0};
	}
	
	Arena* selected = &scratch_arenas_d[available_scratch_idx];
	if(selected->offset == 0)
	{
		*selected = arena_alloc(size);
		in_use++;
	}
	return arena_temp_begin(selected);
		
}
Internal void temp_arena_scratch_end(Temp_Arena arena)
{
	in_use--;
	arena_temp_end(arena);
}


	



typedef struct
{
	u8* string_data;
	u64 size;

}String8;

#define U8_STR_LIT(s)  { (u8*)s } 
#define STR8_LIT(s) (String8){ (u8*)(s), strlen(s) }

Internal String8 string8_lit_fmt(Arena* arena, char* fmt, ...)
{
	if(!arena || !fmt)
		return (String8){0};

	String8 str = {0};
	va_list args;
	va_start(args, fmt);
	va_list args_copy;
	va_copy(args_copy, args);
	u32 needed_bytes = vsnprintf(0,0,fmt, args_copy) + 1;

	va_end(args_copy);


	str.string_data = (u8*)arena_push(arena, needed_bytes);
	str.size = vsnprintf((char*)str.string_data, needed_bytes, fmt, args);

	va_end(args);
	return str;


}

Internal String8* string8_alloc_arena(Arena* arena, u8* str, size_t size)
{


	String8* d_str = (String8*)arena_push(arena, sizeof(*d_str)); 
	d_str->string_data = str;
	d_str->size = size;
	return d_str;
	
}

Internal String8* string8_alloc_list_arena(Arena* arena, size_t count)
{
	String8* d_str = (String8*)arena_push(arena, sizeof(*d_str) * count); 
	return d_str;
	
}

Internal void string8_cpy(String8* dest, u8* src, size_t size)
{
	if(!dest || !src || !size)
	{
		fprintf(stderr, "Bad string copy\n");
		return;
	}
	size_t new_str_size = min(size, dest->size - size);
	dest->size = new_str_size;
	memcpy(dest->string_data, src, new_str_size);;

	
}
Internal size_t string8_get_size(String8* str)
{
	if(!str)
		return 0;
	return str->size;
}

Internal String8* string8_split(Arena* arena, u8* str, u8 c)
{
	u64 delim_count = 0;	
	for(u64 idx = 0; idx < strlen((char*)str); ++ idx)
	{

		if(str[idx] == c)
			++delim_count;
	}

	String8* str_array = (String8*)arena_push(arena, (delim_count + 1) * sizeof(String8));

	u64 offset = 0;

	for(u64 idx = 0; idx < (delim_count + 1); ++idx)
	{

		str_array[idx].string_data = (u8*)arena_push(arena, strlen((char*)str));
		for(u64 j = 0; j < strlen((char*)str); ++j)
		{
		
			if(str[j + offset] == c || str[j + offset] == 0)
				break;

			str_array[idx].string_data[j] = str[j + offset];
			str_array[idx].size++;
		}

		offset += str_array[idx].size + 1; //plus 1 to account for the delimeter

	}


	return str_array;
	


}

Internal u8 string8_char_at(String8* str, u64 idx)
{
	if(!str || idx >= str->size)
	{
		fprintf(stderr, "Invalid idx for function\n");
		return 0;
	}
	return str->string_data[idx];
}
Internal void string8_range(String8* src, size_t start, size_t end, String8* dest)
{
	dest->size = start - end;
	while(start >= end)
	{
		src->string_data[start] = dest->string_data[start];
		start++;
	}
}


Internal b32 string8_match(String8* str_a, String8* str_b)
{
	if(str_a->size != str_b->size)
		return false;


	u64 str_len = str_a->size;
	for(u64 idx = 0; idx < str_len; ++idx)
		if(str_a->string_data[idx] != str_b->string_data[idx])
			return false;

	return true;


}


typedef struct
{
	u16* string_data;
	u64 size;

}String16;

#define U16_STR_LIT(s)  { (u16*)s } 
#define STR16_LIT(s) (String16){ (u16*)(s), strlen(s) }
Internal String16 string16_lit_fmt(Arena* arena, char* fmt, ...)
{
	if(!arena || !fmt)
		return (String16){0};

	String16 str = {0};
	va_list args;
	va_start(args, fmt);
	va_list args_copy;
	va_copy(args_copy, args);
	u32 needed_bytes = vsnprintf(0,0,fmt, args_copy) + 1;

	va_end(args_copy);


	str.string_data = (u16*)arena_push(arena, needed_bytes);
	str.size = vsnprintf((char*)str.string_data, needed_bytes, fmt, args);

	va_end(args);
	return str;


}



Internal u64 u16_len(const u16* str)
{
	u64 len = 0;
	while(str && str[len] != 0)
	{
		++len;
	}
	return len;
}

Internal String16* string16_split(Arena* arena, const u16* str, u16 delim)
{
	if(!str) return 0;

	u64 len = u16_len(str);
	u64 delim_count = 0;
	for(u64 idx = 0; idx < len; ++idx)
	{
		if(str[idx] == delim)
		{
			++delim_count;
		}
	}

	u64 part_count = delim_count + 1;
	String16* str_array = (String16*)arena_push(arena, part_count * sizeof(String16));

	u64 offset = 0;
	for(u64 idx = 0; idx < part_count; ++idx)
	{
		u64 start = (offset <= len) ? offset : len;
		u64 part_len = 0;
		while((start + part_len) < len && str[start + part_len] != delim)
		{
			++part_len;
		}

		// Allocate +1 u16 for trailing NUL terminator
		u16* buf = (u16*)arena_push(arena, (part_len + 1) * sizeof(u16));
		for(u64 j = 0; j < part_len; ++j)
		{
			buf[j] = str[start + j];
		}
		buf[part_len] = 0;

		str_array[idx].string_data = buf;
		str_array[idx].size = part_len;

		offset = start + part_len;
		if(offset < len && str[offset] == delim)
		{
			++offset; // skip delimiter
		}
	}

	return str_array;
}



