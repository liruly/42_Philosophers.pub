# データ構造の解説

- このシミュレーションは、主に3つの構造体と1つの列挙型によって管理されています。これらは `includes/philo.h` で定義されています。

## `e_msg_type` (列挙型)

- 哲学者の状態メッセージの種類を定義します。これにより、マジックナンバーを避け、コードの可読性を高めています。

```c
typedef enum e_msg_type
{
	msg_fork,    // "has taken a fork"
	msg_eat,     // "is eating"
	msg_sleep,   // "is sleeping"
	msg_think,   // "is thinking"
	msg_die      // "died"
}	t_msg_type;
```

## `t_config` (構造体)

- シミュレーションの初期設定値を保持します。プログラム起動時にコマンドライン引数から読み取った値が格納されます。

```c
typedef struct s_config
{
	int			num_philo;      // 哲学者の数
	long		time_to_die;    // 死亡までの時間 (ms)
	long		time_to_eat;    // 食事にかかる時間 (ms)
	long		time_to_sleep;  // 睡眠にかかる時間 (ms)
	int			min_meal;       // 最低食事回数 (オプション)
}				t_config;
```

## `t_philo` (構造体)

- 一人の哲学者に関する全ての情報を保持します。各哲学者のスレッドは、この構造体へのポインタを介して自身の状態や共有リソースにアクセスします。

```c
typedef struct s_philo
{
	t_config		config;         // 設定値のコピー
	int				id;             // 哲学者のID (1-indexed)
	bool			*end;           // シミュレーション終了フラグへのポインタ
	int				meal_cnt;       // 食事をした回数
	int				*min_meal_cnt;  // 全哲学者の最小食事回数へのポインタ
	long			last_meal;      // 最後に食事を開始した時刻
	pthread_t		thread;         // スレッド識別子
	pthread_mutex_t	*left_fork;     // 左のフォーク (mutex) へのポインタ
	pthread_mutex_t	*right_fork;    // 右のフォーク (mutex) へのポインタ
	pthread_mutex_t	*msg_mutex;     // メッセージ出力用mutexへのポインタ
	pthread_mutex_t	*end_mutex;     // 終了フラグ用mutexへのポインタ
	pthread_mutex_t	*meal_mutex;    // 食事データ用mutexへのポインタ
}			t_philo;
```

- **ポインタの役割**: `*end` や `*..._mutex` などのポインタは、シミュレーション全体で共有されるデータへの参照です。これにより、各哲学者が独立しつつも、全体の状況を共有・同期できるようになっています。

## `t_data` (構造体)

- シミュレーション全体の管理情報を集約する、最も中心的な構造体です。哲学者やフォークの配列、共有ミューテックスなどを保持します。

```c
typedef struct s_data
{
	t_config		config;         // シミュレーション設定
	bool			end;            // シミュレーション終了フラグ
	int				min_meal_cnt;   // 最小食事回数
	t_philo			*philos;        // 全哲学者の配列 (`t_philo *`)
	pthread_mutex_t	*forks;         // 全フォークの配列 (`pthread_mutex_t *`)
	pthread_mutex_t	msg_mutex;      // メッセージ出力用ミューテックス
	pthread_mutex_t	end_mutex;      // 終了フラグ用ミューテックス
	pthread_mutex_t	meal_mutex;     // 食事データ用ミューテックス
	pthread_t		supervisor;     // 監視役スレッドの識別子
}			t_data;
```