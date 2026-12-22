lib=${ATOMSK_DWM_LIB:-/usr/lib/atomsk-dwm}
share=${ATOMSK_DWM_SHARE:-/usr/share/atomsk-dwm}
cache=${ATOMSK_DWM_CACHE:-${XDG_CACHE_HOME:-$HOME/.cache}/atomsk-dwm}
hypr_cache=${ATOMSK_CACHE_DIR:-${HYPRISM_CACHE_DIR:-${XDG_CACHE_HOME:-$HOME/.cache}/atomsk}}
hypr_config=${ATOMSK_CONFIG:-${HYPRISM_CONFIG:-${XDG_CONFIG_HOME:-$HOME/.config}/atomsk/user.json}}
runtime=${XDG_RUNTIME_DIR:-$cache}
display_id=${DISPLAY:-:0}
pid_file="$runtime/atomsk-dwm-${display_id//[^0-9]/_}.pid"

config_value() {
  jq -r "$1 // empty" "$hypr_config" 2>/dev/null || true
}

config_path() {
  local value
  value=$(config_value "$1")
  value=${value/#\~/$HOME}
  printf '%s\n' "${value:-$2}"
}

theme_value() {
  jq -r --arg key "$1" '.[$key] // empty' "$cache/theme.json" 2>/dev/null || true
}

current_wallpaper() {
  local newest= image= source candidate
  for source in "$hypr_cache/state/current-wallpaper" "$hypr_cache/theme/theme.json" "$cache/wallpaper"; do
    [[ -s $source ]] || continue
    [[ -z $newest || $source -nt $newest ]] || continue
    if [[ $source == *.json ]]; then
      candidate=$(jq -r '.wallpaper // empty' "$source" 2>/dev/null || true)
    else
      candidate=$(head -n1 "$source")
    fi
    [[ -f $candidate ]] || continue
    newest=$source
    image=$candidate
  done
  printf '%s\n' "$image"
}

preferred_screen() {
  awk '
    NR == FNR { if ($2 == "connected") connected[$1] = 1; next }
    FNR == 1 { next }
    $NF ~ /^(eDP|LVDS|DSI)/ { internal = $1 + 1; next }
    connected[$NF] { external = $1 + 1; exit }
    END { print external ? external : internal + 0 }
  ' <(xrandr --current 2>/dev/null) <(xrandr --listactivemonitors 2>/dev/null)
}

signal_dwm() {
  local pid caught
  [[ -s $pid_file ]] || return 0
  pid=$(<"$pid_file")
  [[ $(cat "/proc/$pid/comm" 2>/dev/null || true) == atomsk-dwm ]] || return 0
  if [[ $1 == USR1 ]]; then
    caught=$(awk '/^SigCgt:/ {print $2}' "/proc/$pid/status")
    ((16#${caught:-0} & 0x200)) || return 0
  fi
  kill "-$1" "$pid"
}

refresh_status() {
  pkill -USR1 -u "$(id -u)" -f "^bash $lib/status\$" 2>/dev/null || true
}
